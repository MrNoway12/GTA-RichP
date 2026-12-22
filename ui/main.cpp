#include <QApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QHostAddress>
#include <QThread>
#include <QTime>
#include <QIcon>
#include <QHash>
#include <QStringList>
#include <QMainWindow>
#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedWidget>
#include <QCheckBox>
#include <QComboBox>
#include <QTimer>
#include <QTcpSocket>
#include <QProcess>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QCloseEvent>
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>
#include <QElapsedTimer>
#include <QStyle>
#include <QFileInfo>
#include <QDir>
#include <QCoreApplication>
#include <QScrollArea>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QSharedPointer>

namespace {
const QString accent = "#35D6C5";
const QStringList languages = {"English","Français","Español","Deutsch","Русский","中文","日本語"};
QString translated(int language, const QString &source) {
    static const QHash<QString, QStringList> words = {
        {"Home",{"Home","Accueil","Inicio","Startseite","Главная","主页","ホーム"}},
        {"Presence",{"Presence","Présence","Presencia","Präsenz","Присутствие","状态","プレゼンス"}},
        {"Settings",{"Settings","Paramètres","Ajustes","Einstellungen","Настройки","设置","設定"}},
        {"Patch notes",{"Patch notes","Notes de version","Notas de versión","Versionshinweise","Примечания","更新日志","更新履歴"}},
        {"Welcome back.",{"Welcome back.","Content de vous revoir.","¡Qué bueno verte!","Willkommen zurück.","С возвращением.","欢迎回来。","おかえりなさい。"}},
        {"Your session status and Discord presence at a glance.",{"Your session status and Discord presence at a glance.","L’état de votre session et votre présence Discord en un coup d’œil.","El estado de tu sesión y presencia de Discord de un vistazo.","Sitzungsstatus und Discord-Präsenz auf einen Blick.","Статус сессии и Discord одним взглядом。","一览会话状态和 Discord 状态。","セッションとDiscordの状態をひと目で確認。"}},
        {"GAME SESSION",{"GAME SESSION","SESSION DE JEU","SESIÓN DE JUEGO","SPIELSITZUNG","ИГРОВАЯ СЕССИЯ","游戏会话","ゲームセッション"}},
        {"PROCESS STATUS",{"PROCESS STATUS","ÉTAT DU PROCESSUS","ESTADO DEL PROCESO","PROZESSSTATUS","СТАТУС ПРОЦЕССА","进程状态","プロセス状態"}},
        {"DISCORD RICH PRESENCE",{"DISCORD RICH PRESENCE","PRÉSENCE DISCORD","PRESENCIA DE DISCORD","DISCORD-PRÄSENZ","СТАТУС DISCORD","Discord 状态","Discordプレゼンス"}},
        {"Not detected",{"Not detected","Non détecté","No detectado","Nicht erkannt","Не обнаружено","未检测到","未検出"}},
        {"Waiting for Discord desktop",{"Waiting for Discord desktop","En attente de Discord","Esperando a Discord","Warte auf Discord","Ожидание Discord","等待 Discord","Discord待機中"}},
        {"Pause presence",{"Pause presence","Mettre en pause","Pausar presencia","Präsenz pausieren","Приостановить","暂停状态","一時停止"}},
        {"Resume presence",{"Resume presence","Reprendre","Reanudar presencia","Präsenz fortsetzen","Возобновить","恢复状态","再開"}},
        {"Presence enabled",{"Presence enabled","Présence activée","Presencia activada","Präsenz aktiviert","Статус включён","状态已启用","プレゼンス有効"}},
        {"Presence paused",{"Presence paused","Présence en pause","Presencia pausada","Präsenz pausiert","Статус приостановлен","状态已暂停","プレゼンス一時停止"}},
        {"Preferences",{"Preferences","Préférences","Preferencias","Einstellungen","Параметры","偏好设置","設定"}},
        {"Language",{"Language","Langue","Idioma","Sprache","Язык","语言","言語"}},
        {"Choose the language used throughout the app.",{"Choose the language used throughout the app.","Choisissez la langue de l’application.","Elige el idioma de la aplicación.","Wählen Sie die Sprache der Anwendung.","Выберите язык приложения.","选择应用程序语言。","アプリの表示言語を選択します。"}},
        {"Start with Windows",{"Start with Windows","Démarrer avec Windows","Iniciar con Windows","Mit Windows starten","Запускать с Windows","随 Windows 启动","Windows起動時に実行"}},
        {"Check for updates",{"Check for updates","Rechercher des mises à jour","Buscar actualizaciones","Nach Updates suchen","Проверить обновления","检查更新","更新を確認"}},
        {"Check what Discord displays while VODKA is running.",{"Control what Discord displays while VODKA is running.","Contrôlez ce que Discord affiche lorsque VODKA fonctionne.","Controla lo que muestra Discord mientras VODKA está en ejecución.","Steuere die Discord-Anzeige, während VODKA läuft.","Управляйте отображением Discord во время работы VODKA.","控制 VODKA 运行时 Discord 显示的内容。","VODKA実行中にDiscordに表示する内容を管理します。"}},
        {"What's new",{"What's new","Nouveautés","Novedades","Neuigkeiten","Что нового","更新内容","更新内容"}},
        {"APP READY",{"APP READY","APPLICATION PRÊTE","APLICACIÓN LISTA","APP BEREIT","ПРИЛОЖЕНИЕ ГОТОВО","应用已就绪","アプリ準備完了"}},
        {"Waiting for game",{"Waiting for game","En attente du jeu","Esperando al juego","Warte auf Spiel","Ожидание игры","等待游戏","ゲーム待機中"}},
        {"Game detected",{"Game detected","Jeu détecté","Juego detectado","Spiel erkannt","Игра обнаружена","已检测到游戏","ゲームを検出"}},
        {"Session monitoring active",{"Session monitoring active","Surveillance de session active","Supervisión de sesión activa","Sitzungsüberwachung aktiv","Мониторинг активен","会话监控已启动","セッション監視中"}},
        {"Custom Presence",{"Custom Presence","Présence personnalisée","Presencia personalizada","Benutzerdefinierte Präsenz","Пользовательский статус","自定义状态","カスタムプレゼンス"}},
        {"Custom Rich Presence",{"Custom Rich Presence","Présence Discord personnalisée","Presencia personalizada de Discord","Benutzerdefinierte Discord-Präsenz","Настраиваемый статус Discord","自定义 Discord 状态","カスタムDiscordプレゼンス"}},
        {"TEXT CONTENT",{"TEXT CONTENT","CONTENU TEXTUEL","CONTENIDO DE TEXTO","TEXTINHALT","ТЕКСТ","文本内容","テキスト内容"}},
        {"Details",{"Details","Détails","Detalles","Details","Подробности","详情","詳細"}},
        {"State",{"State","État","Estado","Status","Состояние","状态","ステータス"}},
        {"Enter your Discord activity details",{"Enter your Discord activity details","Saisissez les détails de votre activité Discord","Introduce los detalles de tu actividad de Discord","Details deiner Discord-Aktivität eingeben","Введите описание активности Discord","输入 Discord 活动详情","Discordアクティビティの詳細を入力"}},
        {"Enter your Discord activity state",{"Enter your Discord activity state","Saisissez l’état de votre activité Discord","Introduce el estado de tu actividad de Discord","Status deiner Discord-Aktivität eingeben","Введите состояние активности Discord","输入 Discord 活动状态","Discordアクティビティの状態を入力"}},
        {"Apply to Discord",{"Apply to Discord","Appliquer à Discord","Aplicar a Discord","Auf Discord anwenden","Применить в Discord","应用到 Discord","Discordに適用"}},
        {"Each field must be 128 characters or fewer.",{"Each field must be 128 characters or fewer.","Chaque champ doit contenir 128 caractères maximum.","Cada campo debe tener 128 caracteres o menos.","Jedes Feld darf höchstens 128 Zeichen enthalten.","Каждое поле должно содержать не более 128 символов.","每个字段最多可输入 128 个字符。","各フィールドは128文字以内にしてください。"}},
        {"Applied! Discord will refresh on the next presence update.",{"Applied! Discord will refresh on the next presence update.","Appliqué ! Discord sera actualisé à la prochaine mise à jour.","¡Aplicado! Discord se actualizará en la próxima actualización de presencia.","Übernommen! Discord wird beim nächsten Präsenz-Update aktualisiert.","Применено! Discord обновится при следующем обновлении статуса.","已应用！Discord 将在下次状态更新时刷新。","適用しました。次回のプレゼンス更新時にDiscordが更新されます。"}},
        {"PROFILES",{"PROFILES","PROFILS","PERFILES","PROFILE","ПРОФИЛИ","配置文件","プロファイル"}},
        {"Load profile",{"Load profile","Charger le profil","Cargar perfil","Profil laden","Загрузить профиль","加载配置文件","プロファイルを読み込む"}},
        {"Save profile",{"Save profile","Enregistrer le profil","Guardar perfil","Profil speichern","Сохранить профиль","保存配置文件","プロファイルを保存"}},
        {"Delete profile",{"Delete profile","Supprimer le profil","Eliminar perfil","Profil löschen","Удалить профиль","删除配置文件","プロファイルを削除"}},
        {"Profiles are saved locally and remain available after restarting the app.",{"Profiles are saved locally and remain available after restarting the app.","Les profils sont enregistrés localement et restent disponibles après le redémarrage.","Los perfiles se guardan localmente y siguen disponibles al reiniciar la aplicación.","Profile werden lokal gespeichert und sind nach einem Neustart weiterhin verfügbar.","Профили сохраняются локально и доступны после перезапуска приложения.","配置文件保存在本地，重启应用后仍可使用。","プロファイルはローカルに保存され、アプリ再起動後も利用できます。"}},
        {"Profile saved.",{"Profile saved.","Profil enregistré.","Perfil guardado.","Profil gespeichert.","Профиль сохранён.","配置文件已保存。","プロファイルを保存しました。"}},
        {"Profile loaded.",{"Profile loaded.","Profil chargé.","Perfil cargado.","Profil geladen.","Профиль загружен.","配置文件已加载。","プロファイルを読み込みました。"}},
        {"Profile deleted.",{"Profile deleted.","Profil supprimé.","Perfil eliminado.","Profil gelöscht.","Профиль удалён.","配置文件已删除。","プロファイルを削除しました。"}},
        {"Profile name cannot be empty.",{"Profile name cannot be empty.","Le nom du profil ne peut pas être vide.","El nombre del perfil no puede estar vacío.","Der Profilname darf nicht leer sein.","Имя профиля не может быть пустым.","配置文件名称不能为空。","プロファイル名を空にすることはできません。"}},
        {"LIVE PREVIEW",{"LIVE PREVIEW","APERÇU EN DIRECT","VISTA PREVIA EN VIVO","LIVE-VORSCHAU","ПРЕДПРОСМОТР","实时预览","ライブプレビュー"}},
        {"Logs",{"Logs","Journaux","Registros","Protokolle","Журналы","日志","ログ"}},
        {"Launch GTA VI through VODKA to begin monitoring.",{"Launch GTA VI through VODKA to begin monitoring.","Lancez GTA VI via VODKA pour commencer la surveillance.","Inicia GTA VI desde VODKA para comenzar la supervisión.","Starte GTA VI über VODKA, um die Überwachung zu beginnen.","Запустите GTA VI через VODKA для начала мониторинга.","通过 VODKA 启动 GTA VI 以开始监控。","VODKAからGTA VIを起動して監視を開始します。"}},

        {"BETA WORKSPACE  /  CUSTOM DISCORD ACTIVITY",{"BETA WORKSPACE  /  CUSTOM DISCORD ACTIVITY","ESPACE BÊTA  /  ACTIVITÉ DISCORD PERSONNALISÉE","ESPACIO BETA  /  ACTIVIDAD PERSONALIZADA DE DISCORD","BETA-BEREICH  /  BENUTZERDEFINIERTE DISCORD-AKTIVITÄT","БЕТА-РАЗДЕЛ  /  НАСТРАИВАЕМАЯ АКТИВНОСТЬ DISCORD","测试工作区  /  自定义 Discord 活动","ベータワークスペース  /  カスタムDiscordアクティビティ"}},
        {"Customise the Details and State shown in your Discord Rich Presence.",{"Customise the Details and State shown in your Discord Rich Presence.","Personnalisez les détails et l’état affichés dans votre présence Discord.","Personaliza los detalles y el estado que aparecen en tu presencia de Discord.","Passe Details und Status deiner Discord-Präsenz an.","Настройте подробности и состояние, отображаемые в Discord.","自定义 Discord 状态中显示的详情和状态。","Discordプレゼンスに表示する詳細とステータスをカスタマイズします。"}},
        {"Changes are applied to the live Discord activity while the game is detected.",{"Changes are applied to the live Discord activity while the game is detected.","Les modifications sont appliquées à l’activité Discord lorsque le jeu est détecté.","Los cambios se aplican a la actividad de Discord cuando se detecta el juego.","Änderungen werden bei erkanntem Spiel direkt auf die Discord-Aktivität angewendet.","Изменения применяются к активности Discord, когда обнаружена игра.","检测到游戏时，更改会应用到实时 Discord 活动。","ゲーム検出中、変更はDiscordアクティビティに反映されます。"}},
        {"Profile name",{"Profile name","Nom du profil","Nombre del perfil","Profilname","Название профиля","配置文件名称","プロファイル名"}},
        {"Profile loaded. Apply to Discord to publish these changes.",{"Profile loaded. Apply to Discord to publish these changes.","Profil chargé. Appliquez-le à Discord pour publier ces modifications.","Perfil cargado. Aplica los cambios a Discord para publicarlos.","Profil geladen. Wende die Änderungen auf Discord an, um sie zu veröffentlichen.","Профиль загружен. Примените изменения в Discord, чтобы опубликовать их.","配置文件已加载。应用到 Discord 以发布这些更改。","プロファイルを読み込みました。Discordに適用して変更を反映してください。"}},
        {"Delete this saved profile?",{"Delete this saved profile?","Supprimer ce profil enregistré ?","¿Eliminar este perfil guardado?","Dieses gespeicherte Profil löschen?","Удалить этот сохранённый профиль?","删除此保存的配置文件？","この保存済みプロファイルを削除しますか？"}},
        {"Recent background-service events and diagnostics.",{"Recent background-service events and diagnostics.","Événements récents et diagnostics du service en arrière-plan.","Eventos recientes y diagnósticos del servicio en segundo plano.","Aktuelle Ereignisse und Diagnosen des Hintergrunddienstes.","Последние события и диагностика фоновой службы.","后台服务的近期事件和诊断信息。","バックグラウンドサービスの最近のイベントと診断。"}},
        {"Refresh logs",{"Refresh logs","Actualiser les journaux","Actualizar registros","Protokolle aktualisieren","Обновить журналы","刷新日志","ログを更新"}},
        {"No backend events have been recorded yet.",{"No backend events have been recorded yet.","Aucun événement du service n’a encore été enregistré.","Todavía no se han registrado eventos del servicio.","Es wurden noch keine Backend-Ereignisse aufgezeichnet.","События фоновой службы ещё не записывались.","尚未记录后台服务事件。","バックエンドイベントはまだ記録されていません。"}},
        {"Select an older version",{"Select an older version","Sélectionner une ancienne version","Seleccionar una versión anterior","Ältere Version auswählen","Выберите предыдущую версию","选择旧版本","以前のバージョンを選択"}},
        {"Load versions",{"Load versions","Charger les versions","Cargar versiones","Versionen laden","Загрузить версии","加载版本","バージョンを読み込む"}},
        {"Install selected version",{"Install selected version","Installer la version sélectionnée","Instalar la versión seleccionada","Ausgewählte Version installieren","Установить выбранную версию","安装所选版本","選択したバージョンをインストール"}},
        {"No downloadable releases are available.",{"No downloadable releases are available.","Aucune version téléchargeable n’est disponible.","No hay versiones descargables disponibles.","Keine herunterladbaren Versionen verfügbar.","Нет доступных версий для загрузки.","没有可下载的发行版本。","ダウンロード可能なリリースはありません。"}},
        {"Select a release, then choose Install.",{"Select a release, then choose Install.","Sélectionnez une version, puis cliquez sur Installer.","Selecciona una versión y después elige Instalar.","Wähle eine Version und anschließend Installieren.","Выберите выпуск, затем нажмите «Установить».","选择一个版本，然后点击安装。","リリースを選択し、インストールを選んでください。"}},
        {"Recent background-service events and diagnostics.",{"Recent background-service events and diagnostics.","Événements récents et diagnostics du service en arrière-plan.","Eventos recientes y diagnósticos del servicio en segundo plano.","Aktuelle Ereignisse und Diagnosen des Hintergrunddienstes.","Последние события и диагностика фоновой службы.","后台服务的近期事件和诊断信息。","バックグラウンドサービスの最近のイベントと診断。"}}

    };
    const int index = qBound(0, language, 6);
    return words.contains(source) ? words.value(source).value(index, source) : source;
}
QLabel *label(const QString &text, const QString &style = {}) {
    auto *w = new QLabel(text); w->setStyleSheet(style); w->setWordWrap(true); return w;
}
QFrame *card() {
    auto *w = new QFrame; w->setObjectName("card");
    w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred); return w;
}
QPushButton *action(const QString &text, bool primary = false) {
    auto *b = new QPushButton(text); b->setCursor(Qt::PointingHandCursor);
    b->setProperty("primary", primary); return b;
}
}

class Window final : public QMainWindow {
    QStackedWidget *pages{};
    QList<QPushButton*> nav;
    QLabel *gameState{}, *discordState{}, *presenceBadge{}, *heroState{}, *elapsed{};
    QPushButton *presenceToggle{};
    QComboBox *languageCombo{};
    QComboBox *channelCombo{};
    QCheckBox *startupCheck{};
    QPlainTextEdit *logView{};
    QSystemTrayIcon *tray{};
    QTimer pollTimer;
    int language = 0;
    bool backendStarted = false;
    bool exiting = false;
    qint64 startedAt = 0;

    QString text(const QString &source) const { return translated(language, source); }
    void rebuildLanguage() {
        const int current = pages->currentIndex();
        while (pages->count()) { QWidget *w=pages->widget(0); pages->removeWidget(w); w->deleteLater(); }
        pages->addWidget(makeHome()); pages->addWidget(makePresence()); pages->addWidget(makeCustomPresence()); pages->addWidget(makeSettings()); pages->addWidget(makeNotes()); pages->addWidget(makeLogs());
        const QStringList names={text("Home"),text("Presence"),text("Custom Presence"),text("Settings"),text("Patch notes"),text("Logs")};
        for(int i=0;i<nav.size();++i) nav[i]->setText(names.value(i));
        if(languageCombo){languageCombo->blockSignals(true);languageCombo->setCurrentIndex(language);languageCombo->blockSignals(false);}
        if(channelCombo){const auto channelState=request("get_state").value("data").toObject();channelCombo->blockSignals(true);channelCombo->setCurrentIndex(channelState.value("update_channel").toString()=="beta" ? 1 : 0);channelCombo->blockSignals(false);}
        selectPage(current);
    }
    QJsonObject request(const QString &command, const QJsonValue &value = QJsonValue()) {
        QTcpSocket socket;
        socket.connectToHost(QHostAddress::LocalHost, 39142);
        if (!socket.waitForConnected(1000)) return QJsonObject{{"ok",false},{"error","The GTA RP background service is not responding. Please close and reopen the application."}};
        QJsonObject payload{{"command",command}};
        if (!value.isUndefined()) payload.insert("value",value);
        socket.write(QJsonDocument(payload).toJson(QJsonDocument::Compact) + "\n");
        if (!socket.waitForBytesWritten(1000)) return QJsonObject{{"ok",false},{"error","The GTA RP background service did not accept the request. Please try again."}};

        // TCP is a byte stream: one readyRead event does not guarantee that the
        // complete newline-terminated JSON response has arrived.
        constexpr qint64 maxResponseBytes = 1024 * 1024;
        QElapsedTimer responseTimer;
        responseTimer.start();
        while (!socket.canReadLine()) {
            if (socket.bytesAvailable() > maxResponseBytes) {
                return QJsonObject{{"ok",false},{"error","The background service response exceeded the maximum allowed size."}};
            }
            const qint64 remaining = 10000 - responseTimer.elapsed();
            if (remaining <= 0 || !socket.waitForReadyRead(static_cast<int>(remaining))) {
                return QJsonObject{{"ok",false},{"error","The GTA RP background service did not return a complete response. Please try again."}};
            }
        }

        const QByteArray responseLine = socket.readLine(maxResponseBytes + 1);
        if (responseLine.size() > maxResponseBytes || !responseLine.endsWith('\n')) {
            return QJsonObject{{"ok",false},{"error","The background service returned an incomplete or oversized response."}};
        }

        QJsonParseError parseError;
        const QJsonDocument document = QJsonDocument::fromJson(responseLine, &parseError);
        if (parseError.error != QJsonParseError::NoError || !document.isObject()) {
            return QJsonObject{{"ok",false},{"error",QString("The background service returned invalid JSON: %1").arg(parseError.errorString())}};
        }
        return document.object();
    }
    bool startBackend() {
        if (request("get_state").value("ok").toBool()) return true;
        const QString backend = QDir(QCoreApplication::applicationDirPath()).filePath("gta-rp-backend.exe");
        if (!QFileInfo::exists(backend)) {
            QMessageBox::critical(this,"GTA RP by Sam","The backend file gta-rp-backend.exe is missing.");
            return false;
        }
        backendStarted = QProcess::startDetached(backend,{"--backend-service"},QCoreApplication::applicationDirPath());
        if (!backendStarted) return false;
        for (int i=0;i<30;i++) {
            QThread::msleep(100);
            if (request("get_state").value("ok").toBool()) return true;
        }
        QMessageBox::critical(this,"GTA RP by Sam","The background service could not be started.");
        return false;
    }
    void applyState() {
        const auto response = request("get_state");
        if (!response.value("ok").toBool()) return;
        const auto s = response.value("data").toObject();
        const bool running = s.value("game_running").toBool();
        const bool connected = s.value("discord_connected").toBool();
        const bool enabled = s.value("presence_enabled").toBool();
        startedAt = s.value("started_at").toVariant().toLongLong();
        if (heroState) { heroState->setText(text(running ? "Game detected" : "Waiting for game")); heroState->setStyleSheet(running ? "background:#183B63;color:#8CC5FF;border:1px solid #2D6092;border-radius:8px;padding:6px 12px;font-size:9px;font-weight:700;letter-spacing:1px;" : "background:#3A2028;color:#FF8795;border:1px solid #713B48;border-radius:8px;padding:6px 12px;font-size:9px;font-weight:700;letter-spacing:1px;"); }
        if (gameState) gameState->setText(running ? text("Session monitoring active") : text("Not detected"));
        if (discordState) discordState->setText(connected ? "Connected / Live" : text("Waiting for Discord desktop"));
        if (presenceBadge) presenceBadge->setText(enabled ? text("Presence enabled") : text("Presence paused"));
        if (presenceToggle) presenceToggle->setText(enabled ? text("Pause presence") : text("Resume presence"));
        if (startupCheck && startupCheck->isChecked()!=s.value("start_with_windows").toBool()) {
            startupCheck->blockSignals(true); startupCheck->setChecked(s.value("start_with_windows").toBool()); startupCheck->blockSignals(false);
        }
        if (elapsed && startedAt > 0) {
            const qint64 seconds = QDateTime::currentSecsSinceEpoch() - startedAt;
            elapsed->setText("Elapsed time  ·  " + QTime(0,0).addSecs(seconds).toString("hh:mm:ss"));
        } else if (elapsed) elapsed->setText("Elapsed time  ·  00:00:00");
    }
    void selectPage(int index) {
        pages->setCurrentIndex(index);
        for (int i=0;i<nav.size();++i) {
            nav[i]->setProperty("active",i==index);
            nav[i]->style()->unpolish(nav[i]); nav[i]->style()->polish(nav[i]);
        }
    }
    QWidget *makeHome() {
        auto *page=new QWidget; auto *root=new QVBoxLayout(page);
        root->setContentsMargins(34,30,34,28); root->setSpacing(22);
        root->addWidget(label("OVERVIEW  /  YOUR GTA VI COMPANION","color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        auto *heading=new QHBoxLayout; auto *titles=new QVBoxLayout;
        titles->addWidget(label(text("Welcome back."),"font-size:29px;font-weight:700;color:#F2F7F8;"));
        titles->addWidget(label(text("Your session status and Discord presence at a glance."),"font-size:13px;color:#8FA4AD;"));
        heading->addLayout(titles); heading->addStretch();
        auto *ready=new QLabel(text("APP READY")); ready->setObjectName("livePill"); heading->addWidget(ready,0,Qt::AlignVCenter); root->addLayout(heading);
        auto *hero=card(); auto *hl=new QVBoxLayout(hero); hl->setContentsMargins(24,22,24,22);
        auto *top=new QHBoxLayout; top->addWidget(label(text("GAME SESSION"),"font-size:10px;font-weight:700;letter-spacing:1.6px;color:#8FA4AD;")); top->addStretch();
        heroState=new QLabel(text("Waiting for game")); heroState->setObjectName("gameState"); heroState->setAlignment(Qt::AlignCenter); heroState->setMinimumWidth(132); heroState->setMinimumHeight(30); heroState->setStyleSheet("background:#3A2028;color:#FF8795;border:1px solid #713B48;border-radius:8px;padding:6px 12px;font-size:9px;font-weight:700;letter-spacing:1px;"); top->addWidget(heroState); hl->addLayout(top);
        auto *callout=label("Leonida is calling.","font-size:23px;font-weight:650;color:#F2F7F8;margin-top:8px;"); callout->setAlignment(Qt::AlignCenter); hl->addWidget(callout);
        auto *heroHint=label(text("Launch GTA VI through VODKA to begin monitoring."),"font-size:12px;color:#8FA4AD;"); heroHint->setAlignment(Qt::AlignCenter); hl->addWidget(heroHint); root->addWidget(hero);
        auto *row=new QHBoxLayout; row->setSpacing(16);
        auto *game=card(); auto *gl=new QVBoxLayout(game); gl->setContentsMargins(22,20,22,20); gl->setSpacing(10);
        gl->addWidget(label(text("PROCESS STATUS"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        gl->addWidget(label("VODKA.EXE","font-size:18px;font-weight:650;color:#F2F7F8;"));
        gameState=label(text("Not detected"),"font-size:12px;color:#9CAFB6;"); gl->addWidget(gameState);
        auto *discord=card(); auto *dl=new QVBoxLayout(discord); dl->setContentsMargins(22,20,22,20); dl->setSpacing(10);
        dl->addWidget(label(text("DISCORD RICH PRESENCE"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        dl->addWidget(label("Discord connection","font-size:18px;font-weight:650;color:#F2F7F8;"));
        discordState=label(text("Waiting for Discord desktop"),"font-size:12px;color:#9CAFB6;"); dl->addWidget(discordState);
        row->addWidget(game); row->addWidget(discord); root->addLayout(row);
        auto *bottom=card(); auto *bl=new QHBoxLayout(bottom); bl->setContentsMargins(22,16,22,16);
        auto *copy=new QVBoxLayout; copy->addWidget(label("PRESENCE CONTROL","font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        copy->addWidget(label("Your Discord status is ready when the game launches.","font-size:12px;color:#B4C4C9;"));
        bl->addLayout(copy); bl->addStretch(); presenceBadge=new QLabel(text("Presence enabled")); presenceBadge->setObjectName("livePill"); bl->addWidget(presenceBadge);
        root->addWidget(bottom); root->addStretch(); root->addWidget(label("GTA RP BY SAM     •     STANDALONE COMPANION","font-size:9px;color:#607780;letter-spacing:1.2px;"));
        return page;
    }
    QWidget *makePresence() {
        auto *page=new QWidget; auto *l=new QVBoxLayout(page); l->setContentsMargins(34,30,34,28); l->setSpacing(18);
        l->addWidget(label("PRESENCE  /  DISCORD","color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        l->addWidget(label("Rich Presence","font-size:29px;font-weight:700;color:#F2F7F8;"));
        l->addWidget(label(text("Check what Discord displays while VODKA is running."),"font-size:13px;color:#8FA4AD;"));
        auto *preview=card(); auto *pl=new QVBoxLayout(preview); pl->setContentsMargins(24,22,24,22); pl->setSpacing(12);
        pl->addWidget(label("PREVIEW","font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        pl->addWidget(label("Grand Theft Auto VI","font-size:20px;font-weight:650;color:#F2F7F8;"));
        pl->addWidget(label("Playing Grand Theft Auto VI","font-size:13px;color:#B4C4C9;"));
        elapsed=label("Elapsed time  ·  00:00:00","font-size:11px;color:#7F969F;"); pl->addWidget(elapsed); l->addWidget(preview);
        auto *controls=card(); auto *cl=new QHBoxLayout(controls); cl->setContentsMargins(22,18,22,18);
        auto *desc=new QVBoxLayout; desc->addWidget(label("Presence status","font-size:14px;font-weight:600;color:#F2F7F8;"));
        desc->addWidget(label("Pause or resume the Discord activity display.","font-size:12px;color:#8FA4AD;"));
        cl->addLayout(desc); cl->addStretch(); presenceToggle=action(text("Pause presence"),true); cl->addWidget(presenceToggle);
        connect(presenceToggle,&QPushButton::clicked,this,[this]{auto r=request("toggle_presence");if(!r.value("ok").toBool())QMessageBox::warning(this,"GTA RP by Sam",r.value("error").toString());applyState();});
        l->addWidget(controls); l->addStretch(); return page;
    }
    QWidget *makeCustomPresence() {
        auto *page=new QWidget;
        auto *root=new QVBoxLayout(page);
        root->setContentsMargins(34,30,34,28);
        root->setSpacing(14);
        root->addWidget(label(text("BETA WORKSPACE  /  CUSTOM DISCORD ACTIVITY"),"color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        root->addWidget(label(text("Custom Rich Presence"),"font-size:29px;font-weight:700;color:#F2F7F8;"));
        root->addWidget(label(text("Customise the Details and State shown in your Discord Rich Presence."),"font-size:13px;color:#8FA4AD;"));
        auto *scroll=new QScrollArea; scroll->setWidgetResizable(true); scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setStyleSheet("QScrollArea { background:transparent; border:0; } QScrollArea > QWidget > QWidget { background:transparent; }");
        auto *content=new QWidget; auto *layout=new QVBoxLayout(content);
        layout->setContentsMargins(0,4,8,4); layout->setSpacing(14);
        auto *textCard=card(); auto *textLayout=new QVBoxLayout(textCard);
        textLayout->setContentsMargins(20,18,20,18); textLayout->setSpacing(10);
        textLayout->addWidget(label(text("TEXT CONTENT"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        textLayout->addWidget(label(text("Details"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *details=new QLineEdit; details->setPlaceholderText(text("Enter your Discord activity details")); details->setMaxLength(128); textLayout->addWidget(details);
        textLayout->addWidget(label(text("State"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *state=new QLineEdit; state->setPlaceholderText(text("Enter your Discord activity state")); state->setMaxLength(128); textLayout->addWidget(state);
        const auto initial=request("get_state").value("data").toObject();
        details->setText(initial.value("details").toString("Playing Grand Theft Auto VI"));
        state->setText(initial.value("state").toString("Exploring Leonida"));
        auto *applyPresence=action(text("Apply to Discord"),true);
        auto *presenceStatus=label(text("Changes are applied to the live Discord activity while the game is detected."),"font-size:11px;color:#8298A1;");
        textLayout->addWidget(applyPresence,0,Qt::AlignLeft); textLayout->addWidget(presenceStatus);
        connect(applyPresence,&QPushButton::clicked,this,[this,details,state,presenceStatus,applyPresence]{
            const QString d=details->text().trimmed(), st=state->text().trimmed();
            if(d.size()>128 || st.size()>128){presenceStatus->setText(text("Each field must be 128 characters or fewer."));presenceStatus->setStyleSheet("font-size:11px;color:#FF8795;");return;}
            applyPresence->setEnabled(false); const auto r=request("set_custom_presence",QJsonObject{{"details",d},{"state",st}}); applyPresence->setEnabled(true);
            presenceStatus->setText(r.value("ok").toBool()?text("Applied! Discord will refresh on the next presence update."):r.value("error").toString());
            presenceStatus->setStyleSheet(r.value("ok").toBool()?"font-size:11px;color:#35D6C5;":"font-size:11px;color:#FF8795;");
        });
        layout->addWidget(textCard);
        auto *profiles=card(); auto *pl=new QVBoxLayout(profiles);
        pl->setContentsMargins(20,18,20,18); pl->setSpacing(9);
        pl->addWidget(label(text("PROFILES"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        auto *profileRow=new QHBoxLayout; auto *profileCombo=new QComboBox; profileCombo->setMinimumWidth(220);
        auto *load=action(text("Load profile"),true); auto *save=action(text("Save profile")); auto *remove=action(text("Delete profile"));
        profileRow->addWidget(profileCombo,1); profileRow->addWidget(load); profileRow->addWidget(save); profileRow->addWidget(remove); pl->addLayout(profileRow);
        auto *profileStatus=label(text("Profiles are saved locally and remain available after restarting the app."),"font-size:11px;color:#8298A1;"); pl->addWidget(profileStatus);
        auto refreshProfiles=[this,profileCombo]{
            const auto response=request("get_profiles"); profileCombo->clear();
            if(!response.value("ok").toBool()) return;
            const auto values=response.value("data").toObject().value("profiles").toArray();
            for(const auto &item:values) profileCombo->addItem(item.toObject().value("name").toString());
        };
        refreshProfiles();
        connect(save,&QPushButton::clicked,this,[this,details,state,profileCombo,profileStatus,refreshProfiles]{
            bool accepted=false; const QString name=QInputDialog::getText(this,text("Save profile"),text("Profile name"),QLineEdit::Normal,profileCombo->currentText(),&accepted).trimmed();
            if(!accepted)return; if(name.isEmpty()){profileStatus->setText(text("Profile name cannot be empty."));return;}
            const auto r=request("save_profile",QJsonObject{{"name",name},{"details",details->text().trimmed()},{"state",state->text().trimmed()}});
            profileStatus->setText(r.value("ok").toBool()?text("Profile saved."):r.value("error").toString()); if(r.value("ok").toBool())refreshProfiles();
        });
        connect(load,&QPushButton::clicked,this,[this,profileCombo,details,state,profileStatus]{
            if(profileCombo->currentText().isEmpty())return;
            const auto r=request("load_profile",profileCombo->currentText());
            if(!r.value("ok").toBool()){profileStatus->setText(r.value("error").toString());return;}
            const auto d=r.value("data").toObject(); details->setText(d.value("details").toString());state->setText(d.value("state").toString());
            profileStatus->setText(text("Profile loaded. Apply to Discord to publish these changes."));
        });
        connect(remove,&QPushButton::clicked,this,[this,profileCombo,profileStatus,refreshProfiles]{
            const QString name=profileCombo->currentText(); if(name.isEmpty())return;
            if(QMessageBox::question(this,text("Delete profile"),text("Delete this saved profile?"))!=QMessageBox::Yes)return;
            const auto r=request("delete_profile",name); profileStatus->setText(r.value("ok").toBool()?text("Profile deleted."):r.value("error").toString());refreshProfiles();
        });
        layout->addWidget(profiles);
        auto *preview=card(); auto *previewLayout=new QVBoxLayout(preview);
        previewLayout->setContentsMargins(20,18,20,18); previewLayout->setSpacing(8);
        previewLayout->addWidget(label(text("LIVE PREVIEW"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        previewLayout->addWidget(label("Grand Theft Auto VI","font-size:19px;font-weight:650;color:#F2F7F8;"));
        auto *previewDetails=label(details->text(),"font-size:12px;color:#A9BBC1;");
        auto *previewState=label(state->text(),"font-size:12px;color:#8298A1;");
        previewLayout->addWidget(previewDetails); previewLayout->addWidget(previewState);
        connect(details,&QLineEdit::textChanged,previewDetails,&QLabel::setText);
        connect(state,&QLineEdit::textChanged,previewState,&QLabel::setText);
        layout->addWidget(preview); layout->addStretch(); scroll->setWidget(content); root->addWidget(scroll,1);
        return page;
    }
    QWidget *makeSettings() {
        auto *page=new QWidget; auto *l=new QVBoxLayout(page); l->setContentsMargins(34,30,34,28); l->setSpacing(18);
        l->addWidget(label("SETTINGS  /  APPLICATION","color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        l->addWidget(label(text("Preferences"),"font-size:29px;font-weight:700;color:#F2F7F8;"));
        auto *c=card(); auto *cl=new QVBoxLayout(c); cl->setContentsMargins(22,20,22,20); cl->setSpacing(16);
        auto *lang=new QHBoxLayout; auto *ll=new QVBoxLayout;
        ll->addWidget(label(text("Language"),"font-size:14px;font-weight:600;color:#F2F7F8;"));
        ll->addWidget(label(text("Choose the language used throughout the app."),"font-size:12px;color:#8FA4AD;"));
        lang->addLayout(ll); lang->addStretch(); languageCombo=new QComboBox; languageCombo->addItems(languages); languageCombo->setFixedWidth(150); lang->addWidget(languageCombo); cl->addLayout(lang);
        startupCheck=new QCheckBox(text("Start with Windows")); startupCheck->setStyleSheet("color:#EAF1F3;font-size:13px;"); cl->addWidget(startupCheck);
        auto *updates=action(text("Check for updates"),true); cl->addWidget(updates,0,Qt::AlignLeft);
        auto *versionRow=new QHBoxLayout;
        auto *olderVersions=new QComboBox; olderVersions->setMinimumWidth(280);
        olderVersions->addItem(text("Select an older version"));
        auto *refreshVersions=action(text("Load versions"));
        auto *installVersion=action(text("Install selected version"),true); installVersion->setEnabled(false);
        versionRow->addWidget(olderVersions,1); versionRow->addWidget(refreshVersions); versionRow->addWidget(installVersion); cl->addLayout(versionRow);
        auto *versionStatus=label(text("Choose a previous release to install it."),"font-size:11px;color:#8298A1;"); cl->addWidget(versionStatus);
        auto versionTags=QSharedPointer<QHash<QString,QString>>::create();
        auto *channelRow=new QHBoxLayout;
        channelRow->addWidget(label("Update channel","font-size:13px;font-weight:600;color:#F2F7F8;"));
        channelRow->addStretch(); channelCombo=new QComboBox; channelCombo->addItems({"Stable","Beta"});
        channelCombo->setFixedWidth(150); channelRow->addWidget(channelCombo); cl->addLayout(channelRow);
        connect(channelCombo,qOverload<int>(&QComboBox::currentIndexChanged),this,[this](int index){
            auto r=request("set_channel",QString(index==1 ? "beta" : "stable"));
            if(!r.value("ok").toBool()) QMessageBox::warning(this,"Update channel",r.value("error").toString());
            else QMessageBox::information(this,"Update channel",index==1 ? "Beta channel selected. Preview releases will be offered." : "Stable channel selected.");
        });
        connect(languageCombo,qOverload<int>(&QComboBox::currentIndexChanged),this,[this](int index){
            auto r=request("set_language",index); if(!r.value("ok").toBool())QMessageBox::warning(this,"GTA RP by Sam",r.value("error").toString());
            else {language=index; rebuildLanguage();}
        });
        connect(startupCheck,&QCheckBox::toggled,this,[this](bool enabled){
            auto r=request("set_startup",enabled);
            if(!r.value("ok").toBool()) {
                const QString error=r.value("error").toString().isEmpty() ? "Windows could not change the startup setting. No additional error details were returned." : r.value("error").toString();
                startupCheck->blockSignals(true); startupCheck->setChecked(!enabled); startupCheck->blockSignals(false);
                QMessageBox::critical(this, enabled ? "Could not enable Start with Windows" : "Could not disable Start with Windows", error);
            } else {
                QMessageBox::information(this,"GTA RP by Sam",enabled ? "GTA RP by Sam will start when you sign in to Windows." : "GTA RP by Sam will no longer start automatically with Windows.");
            }
        });
        connect(refreshVersions,&QPushButton::clicked,this,[this,olderVersions,refreshVersions,installVersion,versionStatus,versionTags]{
            refreshVersions->setEnabled(false); versionStatus->setText(text("Loading available releases..."));
            const auto response=request("list_releases"); refreshVersions->setEnabled(true);
            if(!response.value("ok").toBool()){versionStatus->setText(response.value("error").toString());return;}
            olderVersions->clear(); olderVersions->addItem(text("Select an older version")); versionTags->clear();
            const auto releases=response.value("data").toObject().value("releases").toArray();
            for(const auto &item:releases){
                const auto release=item.toObject(); const QString tag=release.value("tag").toString();
                const QString name=release.value("name").toString();
                if(tag.isEmpty()) continue;
                const QString display=name.isEmpty()?tag:name+" ("+tag+")";
                olderVersions->addItem(display); (*versionTags)[display]=tag;
            }
            versionStatus->setText(releases.isEmpty()?text("No downloadable releases are available."):text("Select a release, then choose Install."));
        });
        connect(olderVersions,qOverload<int>(&QComboBox::currentIndexChanged),this,[olderVersions,installVersion](int index){
            installVersion->setEnabled(index>0);
        });
        connect(installVersion,&QPushButton::clicked,this,[this,olderVersions,versionStatus,versionTags]{
            const QString choice=olderVersions->currentText();
            const QString tag=versionTags->value(choice);
            if(tag.isEmpty()) return;
            if(QMessageBox::question(this,text("Install selected version"),text("Install ")+tag+text("? This may replace your current version. Your settings will be preserved."))!=QMessageBox::Yes)return;
            const auto installed=request("install_version",tag);
            if(installed.value("ok").toBool()){
                QMessageBox::information(this,text("Version installer"),installed.value("data").toObject().value("message").toString());
                exiting=true; request("shutdown"); qApp->quit();
            } else versionStatus->setText(installed.value("error").toString());
        });
        connect(updates,&QPushButton::clicked,this,[this]{
            auto r=request("check_update");
            if(!r.value("ok").toBool()){QMessageBox::warning(this,"Update check failed",r.value("error").toString());return;}
            auto d=r.value("data").toObject();
            if(!d.value("available").toBool()){QMessageBox::information(this,"GTA RP by Sam","You're already using the latest version.");return;}
            if(QMessageBox::question(this,"Update available","Version "+d.value("tag").toString()+" is available. Download and install it now?")==QMessageBox::Yes){
                auto installed=request("install_update");
                if(installed.value("ok").toBool()){QMessageBox::information(this,"GTA RP by Sam",installed.value("data").toObject().value("message").toString());exiting=true;request("shutdown");qApp->quit();}
                else QMessageBox::critical(this,"Update failed",installed.value("error").toString());
            }
        });
        l->addWidget(c); l->addStretch(); return page;
    }
    QWidget *makeNotes() {
        auto *page=new QWidget; auto *root=new QVBoxLayout(page);
        root->setContentsMargins(34,30,34,28); root->setSpacing(14);
        root->addWidget(label("RELEASE NOTES  /  CHANGE HISTORY","color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        root->addWidget(label(text("What's new"),"font-size:29px;font-weight:700;color:#F2F7F8;"));

        auto *scroll=new QScrollArea; scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setStyleSheet("QScrollArea { background:transparent; border:0; } QScrollArea > QWidget > QWidget { background:transparent; }");
        auto *list=new QWidget; auto *items=new QVBoxLayout(list);
        items->setContentsMargins(0,2,8,2); items->setSpacing(12);
        const QList<QPair<QString,QString>> notes={
            {"v0.5.0-beta.4  ·  Custom Details and State (development)","Made the Details and State fields functional. Custom text is sent to the Rust background service and applied to the live Discord Rich Presence without restarting the app. Each field supports up to 128 characters. Changes are session-only in this first implementation; saving profiles and persistence are planned for later Beta work."},
            {"v0.5.0-beta.3  ·  Custom Presence UI foundations","Added the Custom Presence page with visual placeholders for Details, State, large and small images, profiles and a live preview. Refreshed vertical and horizontal scrollbars. These controls were visual-only in Beta.3."},
            {"v0.5.0-beta.2  ·  Stable reliability fixes integrated into Beta","Integrated the tested Stable v0.4.7 improvements into the Beta channel: reliable backend response handling, correct Stable/Beta release filtering, manual release channel validation, Beta-to-Stable downgrade support, and stronger settings and updater package protection."},
            {"v0.4.7  ·  Update reliability and channel fixes","Fixed version-history responses when data arrives in fragments. Improved Stable and Beta release filtering, enforced update-channel selection for manual installs, and enabled the Beta-to-Stable downgrade path. Added regression coverage confirming that user settings are preserved during full updates and downgrades."},
            {"v0.4.6-hotfix1  ·  In-app release notes","Added the missing v0.4.5 and v0.4.6 release history to the Patch Notes page. The application version shown in the sidebar is now generated from the package version so it stays accurate on future releases."},
            {"v0.4.6  ·  Windows icon persistence","Fixed the Windows application icon disappearing after an in-app update by embedding the icon into the Qt executable. The updater now rejects incomplete packages that do not contain icon.ico, preserves user settings, and includes regression tests for icon handling."},
            {"v0.4.5  ·  First integration of the Beta channel","Introduced the Stable and Beta update channels, release history with manual rollback to older versions, SHA-256 verification for downloads, and independent discovery of Stable and Beta releases. Stable remains the default channel and production builds do not display Beta branding."},
            {"v0.4.4  ·  Update and startup fixes","Update checks compare the newest stable release against the exact installed app version and do not offer an update when you are already up to date. Windows startup is managed directly through the current-user registry, with clearer success and failure handling."},
            {"v0.4.3-hotfix1  ·  Startup and updater fixes","Fixed updater helper staging so repeated update attempts use a fresh temporary location. Improved Windows startup registration, surfaced actionable error details, and restored the checkbox when Windows rejects the change."},
            {"v0.4.3  ·  Interface polish","Polished the dashboard and overall Qt interface styling. Removed unwanted widget background bars, rebuilt Patch Notes as a scrollable view, added clear red (waiting) and blue (detected) game-status badges, and simplified the Discord Presence preview."},
            {"v0.4.2  ·  Official release","Complete Qt 6 interface redesign. Live VODKA process detection and Discord Rich Presence status, pause/resume controls, seven saved languages, Windows startup, system tray support, and integrated OTA updates. The portable updater replaces the full application package, preserves your settings, and includes rollback protection. Windows GUI mode prevents an unwanted console window."},
            {"v0.4.1  ·  Presence layout","Improved Presence panel spacing so the Leonida state and status badge fit comfortably inside the card."},
            {"v0.4.0  ·  In-app updates","Added GitHub update checks, verified downloads, in-place installation and rollback handling."},
            {"v0.3.5  ·  Patch notes","Redesigned release notes with clearer cards, improved readability and translated history."},
            {"v0.3.4  ·  Multilingual support","Added seven languages with instant switching and saved preferences."},
            {"v0.3.3  ·  Startup and tray","Added Windows startup option and system tray behaviour."},
            {"v0.3.1  ·  Interface redesign","Cleaner VODKA-inspired interface and custom navigation."},
            {"v0.3.0  ·  Standalone GUI","New branding, standalone graphical interface and automatic VODKA process detection."},
            {"v0.2  ·  First graphical interface","Introduced the Windows desktop interface."},
            {"v0.1  ·  Initial release","First Discord Rich Presence implementation."}
        };
        for(const auto &entry:notes) {
            auto *c=card(); c->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Minimum);
            auto *cl=new QVBoxLayout(c); cl->setContentsMargins(20,16,20,16); cl->setSpacing(8);
            const QString noteTitle = text(entry.first);
            const QString noteDescription = text(entry.second);
            auto *title=new QPushButton(QString::fromUtf8("▸  ")+noteTitle);
            title->setCheckable(true); title->setChecked(false); title->setStyleSheet("QPushButton{text-align:left;background:transparent;border:0;padding:2px;color:#35D6C5;font-size:13px;font-weight:700;} QPushButton:hover{color:#7BEBDD;}");
            auto *description=label(noteDescription,"font-size:12px;color:#A9BBC1;line-height:1.35;");
            title->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Minimum);
            description->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Minimum);
            description->hide();
            connect(title,&QPushButton::toggled,this,[this,title,description,entry](bool expanded){
                title->setText(QString::fromUtf8(expanded?"▾  ":"▸  ")+translated(language, entry.first));
                description->setVisible(expanded);
            });
            cl->addWidget(title); cl->addWidget(description);
            items->addWidget(c);
        }
        items->addStretch();
        scroll->setWidget(list); root->addWidget(scroll,1);
        return page;
    }
    QWidget *makeLogs() {
        auto *page=new QWidget; auto *root=new QVBoxLayout(page);
        root->setContentsMargins(34,30,34,28); root->setSpacing(14);
        root->addWidget(label(text("Logs"),"font-size:29px;font-weight:700;color:#F2F7F8;"));
        root->addWidget(label(text("Recent background-service events and diagnostics."),"font-size:13px;color:#8FA4AD;"));
        auto *refresh=action(text("Refresh logs"),true); root->addWidget(refresh,0,Qt::AlignLeft);
        logView=new QPlainTextEdit; logView->setReadOnly(true); logView->setMaximumBlockCount(250);
        logView->setStyleSheet("QPlainTextEdit{background:#101C24;border:1px solid #20343E;border-radius:10px;padding:12px;color:#A9BBC1;font-family:Consolas;font-size:11px;}");
        root->addWidget(logView,1);
        connect(refresh,&QPushButton::clicked,this,[this]{
            const auto response=request("get_logs");
            if(!response.value("ok").toBool()){logView->setPlainText(response.value("error").toString());return;}
            QStringList lines; for(const auto &line:response.value("data").toObject().value("lines").toArray()) lines<<line.toString();
            logView->setPlainText(lines.isEmpty()?text("No backend events have been recorded yet."):lines.join("\n"));
        });
        QTimer::singleShot(0,refresh,&QPushButton::click);
        return page;
    }
    void setupTray() {
        tray=new QSystemTrayIcon(QIcon(QDir(QCoreApplication::applicationDirPath()).filePath("icon.ico")),this);
        auto *menu=new QMenu(this); auto *open=menu->addAction("Open GTA RP by Sam"); auto *quit=menu->addAction("Exit");
        connect(open,&QAction::triggered,this,[this]{show();raise();activateWindow();});
        connect(quit,&QAction::triggered,this,[this]{exiting=true;request("shutdown");qApp->quit();});
        tray->setContextMenu(menu);tray->setToolTip("GTA RP by Sam");tray->show();
        connect(tray,&QSystemTrayIcon::activated,this,[this](QSystemTrayIcon::ActivationReason reason){if(reason==QSystemTrayIcon::Trigger){show();raise();activateWindow();}});
    }
protected:
    void closeEvent(QCloseEvent *event) override {
        if(!exiting && tray && tray->isVisible()){hide();event->ignore();tray->showMessage("GTA RP by Sam","The application is still running in the system tray.",QSystemTrayIcon::Information,1800);}
        else event->accept();
    }
public:
    Window() {
        setWindowIcon(QIcon(QDir(QCoreApplication::applicationDirPath()).filePath("icon.ico")));
#ifdef GTA_RP_BETA
        setWindowTitle("GTA RP by Sam [BETA]");
#else
        setWindowTitle("GTA RP by Sam");
#endif
        resize(1120,760);setMinimumSize(900,650);
        if(!startBackend())QTimer::singleShot(0,qApp,&QCoreApplication::quit);
        const auto initialState=request("get_state");
        if(initialState.value("ok").toBool()) language=initialState.value("data").toObject().value("language").toInt();
        auto *central=new QWidget;auto *outer=new QHBoxLayout(central);outer->setContentsMargins(0,0,0,0);outer->setSpacing(0);
        auto *side=new QFrame;side->setObjectName("sidebar");side->setFixedWidth(226);
        auto *sl=new QVBoxLayout(side);sl->setContentsMargins(18,24,18,18);sl->setSpacing(8);
        auto *brand=new QHBoxLayout;auto *mark=new QLabel("S");mark->setObjectName("brandMark");mark->setFixedSize(40,40);mark->setAlignment(Qt::AlignCenter);
        auto *brandText=new QVBoxLayout;brandText->addWidget(label("GTA RP","font-size:16px;font-weight:800;color:#F2F7F8;letter-spacing:1px;"));
        brandText->addWidget(label(QString("BY SAM  /  v%1").arg(QString::fromLatin1(GTA_RP_VERSION)),"font-size:9px;color:#7F969F;letter-spacing:1px;"));
        brand->addWidget(mark);brand->addSpacing(10);brand->addLayout(brandText);
#ifdef GTA_RP_BETA
        auto *betaBadge=label("BETA","background:#8B5CF6;color:#FFFFFF;border-radius:6px;padding:5px 7px;font-size:9px;font-weight:800;letter-spacing:1px;"); brand->addWidget(betaBadge,0,Qt::AlignTop);
#endif
        brand->addStretch();sl->addLayout(brand);sl->addSpacing(38);
        sl->addWidget(label("WORKSPACE","font-size:9px;font-weight:700;color:#627A84;letter-spacing:1.8px;padding-left:10px;padding-bottom:7px;"));
        pages=new QStackedWidget;const QStringList names={text("Home"),text("Presence"),text("Custom Presence"),text("Settings"),text("Patch notes"),text("Logs")};
        for(int i=0;i<names.size();++i){auto *b=new QPushButton(names[i]);b->setObjectName("navButton");b->setCheckable(true);b->setCursor(Qt::PointingHandCursor);nav.push_back(b);sl->addWidget(b);connect(b,&QPushButton::clicked,this,[this,i]{selectPage(i);});}
        sl->addStretch();auto *status=new QFrame;status->setObjectName("sidebarStatus");auto *st=new QVBoxLayout(status);st->setContentsMargins(13,13,13,13);
        st->addWidget(label("SYSTEM STATUS","font-size:9px;font-weight:700;color:#718891;letter-spacing:1.4px;"));st->addWidget(label("●  Application ready","font-size:11px;color:#AFC1C6;"));sl->addWidget(status);
        auto *content=new QWidget;auto *cr=new QVBoxLayout(content);cr->setContentsMargins(0,0,0,0);cr->addWidget(pages);
        pages->addWidget(makeHome());pages->addWidget(makePresence());pages->addWidget(makeCustomPresence());pages->addWidget(makeSettings());pages->addWidget(makeNotes());pages->addWidget(makeLogs());
        outer->addWidget(side);outer->addWidget(content,1);setCentralWidget(central);selectPage(0);
        setStyleSheet(R"(
            QMainWindow { background:#0B1218; color:#EAF1F3; font-family:"Segoe UI"; }\n            QWidget { background:transparent; color:#EAF1F3; font-family:"Segoe UI"; }
            #sidebar { background:#0D171E; border-right:1px solid #1D3039; }
            #brandMark { background:#173B40; border:1px solid #286C6C; border-radius:12px; color:#42E0CE; font-size:22px; font-weight:800; }
            #navButton { text-align:left; padding:12px 13px; border:0; border-radius:8px; color:#91A5AD; font-size:12px; font-weight:600; background:transparent; }
            #navButton:hover { background:#14242D; color:#EAF1F3; }
            #navButton[active="true"] { background:#17343A; color:#4AE0D0; border-left:3px solid #35D6C5; padding-left:10px; }
            #sidebarStatus { background:#111F27; border:1px solid #203640; border-radius:10px; }
            #card { background:#111E26; border:1px solid #20343E; border-radius:13px; }
            #livePill { background:#153B35; color:#62E0B8; border:1px solid #245C4D; border-radius:10px; padding:7px 10px; font-size:9px; font-weight:700; letter-spacing:1px; }
            #mutedPill { background:#1A2B33; color:#9EB1B8; border:1px solid #2B414B; border-radius:10px; padding:7px 10px; font-size:9px; font-weight:700; letter-spacing:1px; }
            QPushButton { background:#1A2B34; color:#C8D6DA; border:1px solid #2A414B; border-radius:8px; padding:10px 15px; font-size:11px; font-weight:650; }
            QPushButton:hover { background:#223B44; border-color:#3D6B70; }
            QPushButton[primary="true"] { background:#35D6C5; color:#071719; border:0; }
            QComboBox { background:#172832; color:#EAF1F3; border:1px solid #2B414B; border-radius:7px; padding:8px; }
            QScrollBar:vertical { background:transparent; width:8px; margin:4px 2px; border:0; }
            QScrollBar::handle:vertical { background:#40545D; min-height:36px; border-radius:4px; }
            QScrollBar::handle:vertical:hover { background:#71858D; }
            QScrollBar::handle:vertical:pressed { background:#A8BBC1; }
            QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height:0; border:0; background:transparent; }
            QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background:transparent; }
            QScrollBar:horizontal { background:transparent; height:8px; margin:2px 4px; border:0; }
            QScrollBar::handle:horizontal { background:#40545D; min-width:36px; border-radius:4px; }
            QScrollBar::handle:horizontal:hover { background:#71858D; }
            QScrollBar::handle:horizontal:pressed { background:#A8BBC1; }
            QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width:0; border:0; background:transparent; }
            QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal { background:transparent; }
            QLineEdit { background:#172832; color:#EAF1F3; border:1px solid #2B414B; border-radius:7px; padding:9px 10px; }
            QLineEdit:disabled { color:#8298A1; background:#14232B; border-color:#243942; }
            QCheckBox { spacing:10px; }
            QCheckBox::indicator { width:17px; height:17px; }
        )");
        setupTray();
        const auto channelState=request("get_state").value("data").toObject();
        if(channelCombo){channelCombo->blockSignals(true);channelCombo->setCurrentIndex(channelState.value("update_channel").toString()=="beta" ? 1 : 0);channelCombo->blockSignals(false);}
        connect(&pollTimer,&QTimer::timeout,this,[this]{applyState();});pollTimer.start(1000);applyState();
        if(languageCombo){languageCombo->blockSignals(true);languageCombo->setCurrentIndex(language);languageCombo->blockSignals(false);}
    }
};

int main(int argc,char **argv) {
    QApplication app(argc,argv);app.setApplicationName("GTA RP by Sam");app.setQuitOnLastWindowClosed(false);
    Window window;window.show();return app.exec();
}
