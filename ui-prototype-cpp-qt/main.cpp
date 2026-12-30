#include <QApplication>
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
#include <QGraphicsDropShadowEffect>
#include <QSizePolicy>
#include <QFontDatabase>
#include <QStyle>

namespace {
const QString accent = "#35D6C5";
QLabel *label(const QString &text, const QString &style = {}) {
    auto *w = new QLabel(text);
    w->setStyleSheet(style);
    return w;
}
QFrame *card() {
    auto *w = new QFrame;
    w->setObjectName("card");
    w->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    return w;
}
QPushButton *action(const QString &text, bool primary = false) {
    auto *b = new QPushButton(text);
    b->setCursor(Qt::PointingHandCursor);
    b->setProperty("primary", primary);
    return b;
}
}

class Window final : public QMainWindow {
    QStackedWidget *pages{};
    QList<QPushButton*> nav;
    QLabel *gameValue{}, *discordValue{}, *presenceBadge{};
    QPushButton *presenceToggle{};

    QWidget *makeHome() {
        auto *page = new QWidget;
        auto *root = new QVBoxLayout(page);
        root->setContentsMargins(34, 30, 34, 28);
        root->setSpacing(22);
        root->addWidget(label("OVERVIEW  /  YOUR GTA VI COMPANION", "color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        auto *heading = new QHBoxLayout;
        auto *titles = new QVBoxLayout;
        titles->addWidget(label("Welcome back.", "font-size:29px;font-weight:700;color:#F2F7F8;"));
        titles->addWidget(label("Your session status and Discord presence at a glance.", "font-size:13px;color:#8FA4AD;"));
        heading->addLayout(titles);
        heading->addStretch();
        auto *live = new QLabel("●  APP READY");
        live->setObjectName("livePill");
        heading->addWidget(live, 0, Qt::AlignVCenter);
        root->addLayout(heading);

        auto *hero = card();
        auto *heroLayout = new QVBoxLayout(hero);
        heroLayout->setContentsMargins(24,22,24,22);
        auto *top = new QHBoxLayout;
        top->addWidget(label("GAME SESSION", "font-size:10px;font-weight:700;letter-spacing:1.6px;color:#8FA4AD;"));
        top->addStretch();
        auto *gamePill = new QLabel("●  WAITING FOR GAME");
        gamePill->setObjectName("mutedPill");
        top->addWidget(gamePill);
        heroLayout->addLayout(top);
        gameValue = label("Leonida is calling.", "font-size:23px;font-weight:650;color:#F2F7F8;margin-top:8px;");
        heroLayout->addWidget(gameValue);
        heroLayout->addWidget(label("Launch GTA VI through VODKA to begin monitoring.", "font-size:12px;color:#8FA4AD;margin-top:2px;"));
        root->addWidget(hero);

        auto *row = new QHBoxLayout;
        row->setSpacing(16);
        auto *game = card();
        auto *gl = new QVBoxLayout(game); gl->setContentsMargins(22,20,22,20); gl->setSpacing(10);
        gl->addWidget(label("PROCESS STATUS", "font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        gl->addWidget(label("VODKA.EXE", "font-size:18px;font-weight:650;color:#F2F7F8;"));
        auto *gs = new QHBoxLayout;
        gameValue = label("Not detected", "font-size:12px;color:#9CAFB6;");
        gs->addWidget(gameValue); gs->addStretch();
        gl->addLayout(gs);
        auto *discord = card();
        auto *dl = new QVBoxLayout(discord); dl->setContentsMargins(22,20,22,20); dl->setSpacing(10);
        dl->addWidget(label("DISCORD RICH PRESENCE", "font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        dl->addWidget(label("Discord connection", "font-size:18px;font-weight:650;color:#F2F7F8;"));
        discordValue = label("Waiting for Discord desktop", "font-size:12px;color:#9CAFB6;");
        dl->addWidget(discordValue);
        row->addWidget(game); row->addWidget(discord);
        root->addLayout(row);

        auto *bottom = card();
        auto *bl = new QHBoxLayout(bottom); bl->setContentsMargins(22,16,22,16);
        auto *copy = new QVBoxLayout;
        copy->addWidget(label("PRESENCE CONTROL", "font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        copy->addWidget(label("Your Discord status is ready when the game launches.", "font-size:12px;color:#B4C4C9;"));
        bl->addLayout(copy); bl->addStretch();
        presenceBadge = new QLabel("●  ENABLED");
        presenceBadge->setObjectName("livePill");
        bl->addWidget(presenceBadge);
        root->addWidget(bottom);
        root->addStretch();
        root->addWidget(label("GTA RP BY SAM     •     MADE WITH THE HELP OF AI", "font-size:9px;color:#607780;letter-spacing:1.2px;"));
        return page;
    }

    QWidget *makePresence() {
        auto *page = new QWidget; auto *l = new QVBoxLayout(page);
        l->setContentsMargins(34,30,34,28); l->setSpacing(18);
        l->addWidget(label("PRESENCE  /  DISCORD", "color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        l->addWidget(label("Rich Presence", "font-size:29px;font-weight:700;color:#F2F7F8;"));
        l->addWidget(label("Control what Discord displays while VODKA is running.", "font-size:13px;color:#8FA4AD;"));
        auto *c = card(); auto *cl = new QVBoxLayout(c); cl->setContentsMargins(24,22,24,22); cl->setSpacing(15);
        cl->addWidget(label("PREVIEW", "font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        cl->addWidget(label("Grand Theft Auto VI", "font-size:20px;font-weight:650;color:#F2F7F8;"));
        cl->addWidget(label("Exploring Leonida", "font-size:13px;color:#B4C4C9;"));
        cl->addWidget(label("Elapsed time  ·  00:00:00", "font-size:11px;color:#7F969F;"));
        l->addWidget(c);
        auto *controls = card(); auto *ctl = new QHBoxLayout(controls); ctl->setContentsMargins(22,18,22,18);
        auto *desc = new QVBoxLayout; desc->addWidget(label("Presence status", "font-size:14px;font-weight:600;color:#F2F7F8;")); desc->addWidget(label("Pause or resume the Discord activity display.", "font-size:12px;color:#8FA4AD;"));
        ctl->addLayout(desc); ctl->addStretch();
        presenceToggle = action("Pause presence"); ctl->addWidget(presenceToggle);
        QObject::connect(presenceToggle,&QPushButton::clicked,[this]{
            const bool paused = presenceToggle->text()=="Resume presence";
            presenceToggle->setText(paused ? "Pause presence" : "Resume presence");
            presenceBadge->setText(paused ? "●  ENABLED" : "●  PAUSED");
        });
        l->addWidget(controls); l->addStretch(); return page;
    }

    QWidget *makeSettings() {
        auto *page = new QWidget; auto *l = new QVBoxLayout(page);
        l->setContentsMargins(34,30,34,28); l->setSpacing(18);
        l->addWidget(label("SETTINGS  /  APPLICATION", "color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        l->addWidget(label("Preferences", "font-size:29px;font-weight:700;color:#F2F7F8;"));
        auto *c = card(); auto *cl = new QVBoxLayout(c); cl->setContentsMargins(22,20,22,20); cl->setSpacing(16);
        auto *lang = new QHBoxLayout; auto *ll = new QVBoxLayout; ll->addWidget(label("Language", "font-size:14px;font-weight:600;color:#F2F7F8;")); ll->addWidget(label("Choose the language used throughout the app.", "font-size:12px;color:#8FA4AD;")); lang->addLayout(ll); lang->addStretch();
        auto *combo = new QComboBox; combo->addItems({"English","Français","Español","Deutsch","Русский","中文","日本語"}); combo->setFixedWidth(150); lang->addWidget(combo); cl->addLayout(lang);
        cl->addWidget(label("", "border-top:1px solid #263943;"));
        auto *startup = new QCheckBox("Start with Windows"); startup->setStyleSheet("color:#EAF1F3;font-size:13px;"); cl->addWidget(startup);
        auto *updates = action("Check for updates"); cl->addWidget(updates,0,Qt::AlignLeft);
        l->addWidget(c); l->addStretch(); return page;
    }

    QWidget *makeNotes() {
        auto *page = new QWidget; auto *l = new QVBoxLayout(page);
        l->setContentsMargins(34,30,34,28); l->setSpacing(18);
        l->addWidget(label("RELEASE NOTES  /  CHANGE HISTORY", "color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        l->addWidget(label("What's new", "font-size:29px;font-weight:700;color:#F2F7F8;"));
        const QStringList versions = {"v0.4.1   ·   Presence layout","Improved Presence panel spacing so the Leonida state and status badge fit comfortably inside the card.",
                                      "v0.4.0   ·   In-app updates","Added GitHub update checks, verified downloads, in-place installation and rollback handling.",
                                      "v0.3.4   ·   Your language","Added seven-language support with instant switching and saved preferences.",
                                      "v0.3.5   ·   Patch notes","Redesigned release notes with clearer cards, improved readability and smoother scrolling."};
        for (int i=0;i<versions.size();i+=2) { auto *c=card(); auto *cl=new QVBoxLayout(c); cl->setContentsMargins(20,16,20,16); cl->setSpacing(7); cl->addWidget(label(versions[i],"font-size:13px;font-weight:700;color:#35D6C5;")); cl->addWidget(label(versions[i+1],"font-size:12px;color:#A9BBC1;")); l->addWidget(c); }
        l->addStretch(); return page;
    }

    void selectPage(int index) {
        pages->setCurrentIndex(index);
        for (int i=0;i<nav.size();++i) nav[i]->setProperty("active",i==index), nav[i]->style()->unpolish(nav[i]),nav[i]->style()->polish(nav[i]);
    }

public:
    Window() {
        setWindowTitle("GTA RP by Sam — UI concept");
        resize(1120,760); setMinimumSize(900,650);
        auto *central = new QWidget; auto *outer = new QHBoxLayout(central); outer->setContentsMargins(0,0,0,0); outer->setSpacing(0);
        auto *side = new QFrame; side->setObjectName("sidebar"); side->setFixedWidth(226);
        auto *sl = new QVBoxLayout(side); sl->setContentsMargins(18,24,18,18); sl->setSpacing(8);
        auto *brand = new QHBoxLayout;
        auto *mark = new QLabel("S"); mark->setObjectName("brandMark"); mark->setFixedSize(40,40); mark->setAlignment(Qt::AlignCenter);
        auto *brandText = new QVBoxLayout; brandText->addWidget(label("GTA RP", "font-size:16px;font-weight:800;color:#F2F7F8;letter-spacing:1px;")); brandText->addWidget(label("BY SAM  /  v0.4.1", "font-size:9px;color:#7F969F;letter-spacing:1px;"));
        brand->addWidget(mark); brand->addSpacing(10); brand->addLayout(brandText); brand->addStretch(); sl->addLayout(brand); sl->addSpacing(38);
        sl->addWidget(label("WORKSPACE", "font-size:9px;font-weight:700;color:#627A84;letter-spacing:1.8px;padding-left:10px;padding-bottom:7px;"));
        pages = new QStackedWidget;
        const QStringList names={"Home","Presence","Settings","Patch notes"};
        for (int i=0;i<names.size();++i) { auto *b=new QPushButton(names[i]); b->setObjectName("navButton"); b->setCheckable(true); b->setCursor(Qt::PointingHandCursor); nav.push_back(b); sl->addWidget(b); connect(b,&QPushButton::clicked,this,[this,i]{selectPage(i);}); }
        sl->addStretch();
        auto *status = new QFrame; status->setObjectName("sidebarStatus"); auto *st=new QVBoxLayout(status); st->setContentsMargins(13,13,13,13); st->addWidget(label("SYSTEM STATUS","font-size:9px;font-weight:700;color:#718891;letter-spacing:1.4px;")); st->addWidget(label("●  Application ready","font-size:11px;color:#AFC1C6;")); sl->addWidget(status);
        auto *content = new QWidget; auto *cr = new QVBoxLayout(content); cr->setContentsMargins(0,0,0,0); cr->addWidget(pages);
        pages->addWidget(makeHome()); pages->addWidget(makePresence()); pages->addWidget(makeSettings()); pages->addWidget(makeNotes());
        outer->addWidget(side); outer->addWidget(content,1); setCentralWidget(central); selectPage(0);
        setStyleSheet(R"(
            QMainWindow,QWidget { background:#0B1218; color:#EAF1F3; font-family:"Segoe UI"; }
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
            QCheckBox { spacing:10px; }
            QCheckBox::indicator { width:17px; height:17px; }
        )");
    }
};

int main(int argc,char **argv) {
    QApplication app(argc,argv);
    app.setApplicationName("GTA RP by Sam UI Concept");
    Window window; window.show();
    return app.exec();
}
