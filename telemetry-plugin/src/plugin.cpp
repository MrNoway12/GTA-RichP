// GTA RichP's in-process telemetry bridge for ViceHook.
// Read-only native calls run exclusively on ViceHook's game script fiber.
// Alpha.2 currently reports player availability and on-foot/in-vehicle state.
// Map area and mission data remain unset until their native semantics are verified.
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#include <cstdio>
#include <cstdint>

#include "natives.h"

namespace {
HMODULE g_module = nullptr;
SOCKET g_socket = INVALID_SOCKET;
sockaddr_in g_destination{};

uint64_t unix_time_ms() {
    FILETIME file_time{};
    GetSystemTimeAsFileTime(&file_time);
    ULARGE_INTEGER value{};
    value.LowPart = file_time.dwLowDateTime;
    value.HighPart = file_time.dwHighDateTime;
    constexpr uint64_t windows_to_unix_epoch_100ns = 116444736000000000ull;
    if (value.QuadPart < windows_to_unix_epoch_100ns) return 1;
    return (value.QuadPart - windows_to_unix_epoch_100ns) / 10000ull;
}

bool start_transport() {
    WSADATA data{};
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        logLine("GTA RichP telemetry: Winsock initialisation failed");
        return false;
    }
    g_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (g_socket == INVALID_SOCKET) {
        logLine("GTA RichP telemetry: local UDP socket creation failed");
        WSACleanup();
        return false;
    }
    g_destination.sin_family = AF_INET;
    g_destination.sin_port = htons(39143);
    g_destination.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    return true;
}

void publish_snapshot() {
    const Ped player = PLAYER::PLAYER_PED_ID();
    const bool player_available = player.valid() && ENTITY::DOES_ENTITY_EXIST(player);
    const bool in_vehicle = player_available
        && PED::IS_PED_IN_ANY_VEHICLE(player, FALSE, FALSE, FALSE);

    const uint64_t now = unix_time_ms();
    char payload[512]{};
    const int length = std::snprintf(
        payload, sizeof(payload),
        "{\"protocol_version\":1,\"game_build\":\"1.0.2.1\","
        "\"sequence\":%llu,\"timestamp_unix_ms\":%llu,"
        "\"game_running\":true,\"player_available\":%s,"
        "\"area\":null,\"in_vehicle\":%s,\"vehicle\":%s,"
        "\"mission_active\":null,\"mission\":null}",
        static_cast<unsigned long long>(now),
        static_cast<unsigned long long>(now),
        player_available ? "true" : "false",
        player_available ? (in_vehicle ? "true" : "false") : "null",
        (player_available && in_vehicle) ? "\"Vehicle\"" : "null"
    );
    if (length <= 0 || static_cast<size_t>(length) >= sizeof(payload)) return;
    const int sent = sendto(
        g_socket, payload, length, 0,
        reinterpret_cast<const sockaddr*>(&g_destination),
        sizeof(g_destination)
    );
    if (sent == SOCKET_ERROR) {
        // The game must never wait for RichP. UDP send failures are simply retried
        // on the next telemetry interval.
        return;
    }
}

void scriptMain() {
    logLine("GTA RichP telemetry plugin started");
    if (!nativeExists(0x6471F11FF69D8A77ull)
        || !nativeExists(0xD1F0E9882BD42914ull)
        || !nativeExists(0xE2DA35F466854298ull)) {
        logLine("GTA RichP telemetry: required player/vehicle natives are unavailable");
        for (;;) WAIT(1000);
    }
    if (!start_transport()) {
        for (;;) WAIT(1000);
    }

    ULONGLONG last_publish = 0;
    for (;;) {
        const ULONGLONG now = GetTickCount64();
        if (now - last_publish >= 1000) {
            publish_snapshot();
            last_publish = now;
        }
        WAIT(0);
    }
}
} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_module = module;
        scriptRegister(module, scriptMain);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(module);
        if (g_socket != INVALID_SOCKET) {
            closesocket(g_socket);
            g_socket = INVALID_SOCKET;
            WSACleanup();
        }
    }
    return TRUE;
}
