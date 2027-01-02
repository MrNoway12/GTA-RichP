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
#include <QSettings>
#include <QStandardItemModel>
#include <QPainter>
#include <QPainterPath>
#include <QFileInfo>
#include <QDir>
#include <QCoreApplication>
#include <QScrollArea>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QScrollBar>
#include <QSharedPointer>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QPixmap>
#include <QImage>
#include <QUrl>
#include <QRegularExpression>

class HeroBanner : public QFrame {
public:
    using QFrame::QFrame;
protected:
    void paintEvent(QPaintEvent *event) override {
        Q_UNUSED(event);
        QPainter painter(this);
        painter.setRenderHint(QPainter::SmoothPixmapTransform, true);
        QPixmap image(":/home/neon-palm-city-sunset.png");
        if (!image.isNull()) {
            const QSize target=size();
            const QPixmap scaled=image.scaled(target,Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation);
            const QRect source((scaled.width()-target.width())/2,(scaled.height()-target.height())/2,target.width(),target.height());
            QPainterPath clip; clip.addRoundedRect(rect(),13,13); painter.setClipPath(clip);
            painter.drawPixmap(rect(),scaled,source);
            painter.fillRect(rect(),QColor(8,10,24,72));
        } else {
            painter.fillRect(rect(),QColor("#28213A"));
        }
        painter.setPen(QPen(QColor("#51445F"),1));
        painter.drawRoundedRect(rect().adjusted(0,0,-1,-1),13,13);
    }
};

namespace {
const QString accent = "#35D6C5";
const QStringList languages = {"English","Français","Español","Deutsch","Русский","中文","日本語"};
QString translated(int language, const QString &source) {
    static const QHash<QString, QStringList> words = {
        {"Game Session",{"Game Session","Session de jeu","Sesión de juego","Spielsitzung","Игровая сессия","游戏会话","ゲームセッション"}},
        {"Monitor GTA VI, manage your presence and access game services.",{"Monitor GTA VI, manage your presence and access game services.","Surveillez GTA VI, gérez votre présence et accédez aux services du jeu.","Supervisa GTA VI, gestiona tu presencia y accede a los servicios del juego.","Überwache GTA VI, verwalte deine Präsenz und nutze Spieldienste.","Следите за GTA VI, управляйте статусом и используйте игровые сервисы.","监控 GTA VI、管理状态并访问游戏服务。","GTA VIを監視し、プレゼンスを管理してゲームサービスにアクセスします。"}},
        {"Leonida is calling.",{"Leonida is calling.","Leonida vous appelle.","Leonida te llama.","Leonida ruft.","Леонида зовёт.","莱奥尼达在呼唤。","レオニダが呼んでいる。"}},
        {"Your GTA VI companion is ready when the game is detected.",{"Your GTA VI companion is ready when the game is detected.","Votre compagnon GTA VI est prêt dès que le jeu est détecté.","Tu compañero de GTA VI estará listo cuando se detecte el juego.","Dein GTA-VI-Begleiter ist bereit, sobald das Spiel erkannt wird.","Ваш помощник GTA VI готов, когда игра обнаружена.","检测到游戏后，您的 GTA VI 助手即可使用。","ゲームが検出されるとGTA VIコンパニオンを利用できます。"}},
        {"Game Status",{"Game Status","État du jeu","Estado del juego","Spielstatus","Состояние игры","游戏状态","ゲーム状態"}},
        {"Monitoring",{"Monitoring","Surveillance","Supervisión","Überwachung","Мониторинг","监控","モニタリング"}},
        {"Coming soon",{"Coming soon","Bientôt disponible","Próximamente","Demnächst verfügbar","Скоро","即将推出","近日公開"}},
        {"System Overview",{"System Overview","Vue d’ensemble du système","Resumen del sistema","Systemübersicht","Обзор системы","系统概览","システム概要"}},
        {"GTA VI Integration",{"GTA VI Integration","Intégration GTA VI","Integración de GTA VI","GTA-VI-Integration","Интеграция GTA VI","GTA VI 集成","GTA VI連携"}},
        {"Telemetry",{"Telemetry","Télémétrie","Telemetría","Telemetrie","Телеметрия","遥测","テレメトリー"}},
        {"Map Services",{"Map Services","Services cartographiques","Servicios de mapas","Kartendienste","Картографические сервисы","地图服务","マップサービス"}},
        {"Updater",{"Updater","Programme de mise à jour","Actualizador","Updater","Обновление","更新程序","アップデーター"}},
        {"Discord Presence",{"Discord Presence","Présence Discord","Presencia de Discord","Discord-Präsenz","Статус Discord","Discord 状态","Discordプレゼンス"}},
        {"Ready",{"Ready","Prêt","Listo","Bereit","Готово","就绪","準備完了"}},
        {"Running",{"Running","En cours","En ejecución","Wird ausgeführt","Работает","运行中","実行中"}},
        {"Game detected",{"Game detected","Jeu détecté","Juego detectado","Spiel erkannt","Игра обнаружена","已检测到游戏","ゲームを検出"}},
        {"Waiting for game",{"Waiting for game","En attente du jeu","Esperando al juego","Warte auf das Spiel","Ожидание игры","等待游戏","ゲームを待機中"}},
        {"Automatic updates",{"Automatic updates","Mises à jour automatiques","Actualizaciones automáticas","Automatische Updates","Автоматические обновления","自动更新","自動更新"}},
        {"Checks at startup and exit",{"Checks at startup and exit","Vérification au démarrage et à la fermeture","Comprueba al iniciar y salir","Prüfung beim Start und Beenden","Проверка при запуске и выходе","启动和退出时检查","起動時と終了時に確認"}},
        {"Manage",{"Manage","Gérer","Administrar","Verwalten","Управление","管理","管理"}},
        {"Check for updates now",{"Check for updates now","Rechercher les mises à jour","Buscar actualizaciones ahora","Jetzt nach Updates suchen","Проверить обновления","立即检查更新","今すぐ更新を確認"}},
        {"Update channel",{"Update channel","Canal de mise à jour","Canal de actualización","Update-Kanal","Канал обновлений","更新通道","更新チャンネル"}},
        {"Stable selected.",{"Stable selected.","Canal Stable sélectionné.","Se ha seleccionado Stable.","Stable ausgewählt.","Выбран канал Stable.","已选择 Stable。","Stableを選択しました。"}},
        {"Beta selected.",{"Beta selected.","Canal Beta sélectionné.","Se ha seleccionado Beta.","Beta ausgewählt.","Выбран канал Beta.","已选择 Beta。","Betaを選択しました。"}},
        {"Alpha selected.",{"Alpha selected.","Canal Alpha sélectionné.","Se ha seleccionado Alpha.","Alpha ausgewählt.","Выбран канал Alpha.","已选择 Alpha。","Alphaを選択しました。"}},
        {"Apply channel",{"Apply channel","Appliquer le canal","Aplicar canal","Kanal übernehmen","Применить канал","应用通道","チャンネルを適用"}},
        {"Light Mode",{"Light Mode","Mode clair","Modo claro","Heller Modus","Светлая тема","浅色模式","ライトモード"}},
        {"Switch the application to a brighter colour scheme.",{"Switch the application to a brighter colour scheme.","Passez l’application à une palette de couleurs plus claire.","Cambia la aplicación a una combinación de colores más clara.","Wechsle zu einem helleren Farbschema.","Переключите приложение на светлую цветовую схему.","将应用切换为更明亮的配色方案。","アプリを明るい配色に切り替えます。"}},
        {"Light Sidebar",{"Light Sidebar","Barre latérale claire","Barra lateral clara","Helle Seitenleiste","Светлая боковая панель","浅色侧边栏","ライトサイドバー"}},
        {"Use a light sidebar independently of the main application theme.",{"Use a light sidebar independently of the main application theme.","Utilisez une barre latérale claire indépendamment du thème principal.","Usa una barra lateral clara independientemente del tema principal.","Verwende unabhängig vom Hauptdesign eine helle Seitenleiste.","Используйте светлую боковую панель независимо от основной темы.","侧边栏可单独使用浅色外观，不影响应用主主题。","メインテーマとは独立してサイドバーを明るくします。"}},
        {"Minimise to system tray",{"Minimise to system tray","Réduire dans la zone de notification","Minimizar en la bandeja del sistema","In den Infobereich minimieren","Сворачивать в системный трей","最小化到系统托盘","システムトレイに最小化"}},
        {"Keep the application running in the background.",{"Keep the application running in the background.","Laissez l’application fonctionner en arrière-plan.","Mantén la aplicación ejecutándose en segundo plano.","Die Anwendung im Hintergrund weiter ausführen.","Оставить приложение работающим в фоновом режиме.","让应用在后台继续运行。","アプリをバックグラウンドで実行し続けます。"}},
        {"Check for updates automatically",{"Check for updates automatically","Rechercher automatiquement les mises à jour","Buscar actualizaciones automáticamente","Automatisch nach Updates suchen","Автоматически проверять обновления","自动检查更新","更新を自動確認"}},
        {"Automatically check for updates on startup.",{"Automatically check for updates on startup.","Rechercher automatiquement les mises à jour au démarrage.","Buscar actualizaciones automáticamente al iniciar.","Beim Start automatisch nach Updates suchen.","Автоматически проверять обновления при запуске.","启动时自动检查更新。","起動時に更新を自動確認します。"}},
        {"Manage update checks and choose the release channel for this installation.",{"Manage update checks and choose the release channel for this installation.","Gérez les vérifications et choisissez le canal de publication de cette installation.","Administra las comprobaciones y elige el canal de esta instalación.","Verwalte Update-Prüfungen und wähle den Release-Kanal dieser Installation.","Управляйте проверками и выбирайте канал обновлений для этой установки.","管理更新检查并选择此安装使用的发布通道。","更新確認を管理し、このインストールのリリースチャンネルを選択します。"}},
        {"Stable and Beta releases",{"Stable and Beta releases","Versions Stable et Beta","Versiones Stable y Beta","Stable- und Beta-Versionen","Выпуски Stable и Beta","Stable 和 Beta 版本","StableおよびBetaリリース"}},
        {"Beta is available only when a supported published build exists.",{"Beta is available only when a supported published build exists.","Beta est disponible uniquement lorsqu’une version publiée compatible existe.","Beta solo está disponible cuando existe una versión publicada compatible.","Beta ist nur verfügbar, wenn ein unterstützter Build veröffentlicht wurde.","Beta доступна только при наличии опубликованной поддерживаемой сборки.","仅在存在受支持的已发布版本时，Beta 才可用。","対応する公開ビルドがある場合のみBetaを利用できます。"}},
        {"Update availability",{"Update availability","Disponibilité des mises à jour","Disponibilidad de actualizaciones","Update-Verfügbarkeit","Доступность обновлений","更新可用性","更新の有無"}},
        {"Check the selected channel for a newer supported release.",{"Check the selected channel for a newer supported release.","Recherchez une version compatible plus récente sur le canal sélectionné.","Busca una versión compatible más reciente en el canal seleccionado.","Suche im ausgewählten Kanal nach einer neueren unterstützten Version.","Проверить наличие более новой поддерживаемой версии в выбранном канале.","检查所选通道是否有更新的受支持版本。","選択したチャンネルに新しい対応リリースがあるか確認します。"}},
        {"Version selection and downgrade controls will be introduced as the updater evolves.",{"Version selection and downgrade controls will be introduced as the updater evolves.","La sélection de version et les options de rétrogradation seront ajoutées ultérieurement.","La selección de versiones y las opciones para volver a una versión anterior llegarán más adelante.","Versionsauswahl und Downgrade-Steuerung folgen in einer späteren Version.","Выбор версии и управление откатом появятся в будущих версиях.","版本选择和降级控制将在更新程序后续迭代中推出。","バージョン選択とダウングレード機能は今後追加されます。"}},
        {"Telemetry settings are a UI foundation for a future release.",{"Telemetry settings are a UI foundation for a future release.","Les paramètres de télémétrie constituent une base d’interface pour une prochaine version.","Los ajustes de telemetría son una base de interfaz para una versión futura.","Die Telemetrieeinstellungen bilden die UI-Grundlage für eine zukünftige Version.","Настройки телеметрии — основа интерфейса для будущего выпуска.","遥测设置是未来版本的界面基础。","テレメトリー設定は今後のリリースに向けたUI基盤です。"}},
        {"Map settings are a UI foundation for a future release.",{"Map settings are a UI foundation for a future release.","Les paramètres de carte constituent une base d’interface pour une prochaine version.","Los ajustes del mapa son una base de interfaz para una versión futura.","Die Karteneinstellungen bilden die UI-Grundlage für eine zukünftige Version.","Настройки карты — основа интерфейса для будущего выпуска.","地图设置是未来版本的界面基础。","マップ設定は今後のリリースに向けたUI基盤です。"}},
        {"Configure GTA RichP to your preferences.",{"Configure GTA RichP to your preferences.","Configurez GTA RichP selon vos préférences.","Configura GTA RichP según tus preferencias.","Passe GTA RichP an deine Vorlieben an.","Настройте GTA RichP в соответствии со своими предпочтениями.","根据您的偏好配置 GTA RichP。","GTA RichPを好みに合わせて設定します。"}},
        {"Appearance (BETA)",{"Appearance (BETA)","Apparence (BETA)","Apariencia (BETA)","Darstellung (BETA)","Внешний вид (BETA)","外观（BETA）","外観（BETA）"}},
        {"Telemetry (Coming soon)",{"Telemetry (Coming soon)","Télémétrie (bientôt disponible)","Telemetría (próximamente)","Telemetrie (demnächst)","Телеметрия (скоро)","遥测（即将推出）","テレメトリー（近日公開）"}},
        {"Map (Coming soon)",{"Map (Coming soon)","Carte (bientôt disponible)","Mapa (próximamente)","Karte (demnächst)","Карта (скоро)","地图（即将推出）","マップ（近日公開）"}},
        {"Launch GTA RichP automatically when Windows starts.",{"Launch GTA RichP automatically when Windows starts.","Lancer automatiquement GTA RichP au démarrage de Windows.","Iniciar GTA RichP automáticamente al arrancar Windows.","GTA RichP automatisch starten, wenn Windows hochfährt.","Автоматически запускать GTA RichP при запуске Windows.","Windows 启动时自动启动 GTA RichP。","Windowsの起動時にGTA RichPを自動起動します。"}},
        {"Visual preview only. System-tray minimise behaviour is not enabled yet.",{"Visual preview only. System-tray minimise behaviour is not enabled yet.","Aperçu visuel uniquement. La réduction dans la zone de notification n’est pas encore activée.","Solo vista previa. La función de minimizar en la bandeja del sistema aún no está activada.","Nur eine visuelle Vorschau. Das Minimieren in den Infobereich ist noch nicht aktiviert.","Только визуальный предварительный просмотр. Сворачивание в системный трей пока не включено.","仅为视觉预览。最小化到系统托盘的功能尚未启用。","表示のみのプレビューです。システムトレイへの最小化機能はまだ有効ではありません。"}},
        {"Coming soon — planned for a future release.",{"Coming soon — planned for a future release.","Bientôt disponible — prévu dans une prochaine version.","Próximamente: previsto para una futura versión.","Demnächst verfügbar — für eine zukünftige Version geplant.","Скоро — запланировано для будущего выпуска.","即将推出——计划在未来版本中提供。","近日公開 — 今後のリリースで実装予定です。"}},
        {"General",{"General","Général","General","Allgemein","Общие","常规","一般"}},
        {"Update check",{"Update check","Recherche de mises à jour","Comprobación de actualizaciones","Update-Prüfung","Проверка обновлений","更新检查","更新確認"}},
        {"You are already using the latest available release on this channel.",{"You are already using the latest available release on this channel.","Vous utilisez déjà la version disponible la plus récente sur ce canal.","Ya estás usando la versión disponible más reciente de este canal.","Du verwendest bereits die neueste verfügbare Version in diesem Kanal.","Вы уже используете последнюю доступную версию этого канала.","您已在使用此通道中最新的可用版本。","このチャンネルで利用可能な最新リリースをすでに使用しています。"}},
        {"Update available",{"Update available","Mise à jour disponible","Actualización disponible","Update verfügbar","Доступно обновление","有可用更新","アップデートがあります"}},
        {"Update failed",{"Update failed","Échec de la mise à jour","Error al actualizar","Update fehlgeschlagen","Не удалось обновить","更新失败","更新に失敗しました"}},
        {"Open GTA RichP",{"Open GTA RichP","Ouvrir GTA RichP","Abrir GTA RichP","GTA RichP öffnen","Открыть GTA RichP","打开 GTA RichP","GTA RichPを開く"}},
        {"Exit",{"Exit","Quitter","Salir","Beenden","Выход","退出","終了"}},
        {"Unavailable",{"Unavailable","Indisponible","No disponible","Nicht verfügbar","Недоступно","不可用","利用不可"}},
        {"Up to date",{"Up to date","À jour","Actualizado","Auf dem neuesten Stand","Обновлено","已是最新版本","最新の状態"}},
        {"Automatic checks off",{"Automatic checks off","Vérifications automatiques désactivées","Comprobaciones automáticas desactivadas","Automatische Prüfungen deaktiviert","Автоматическая проверка отключена","自动检查已关闭","自動確認はオフです"}},
        {"Show Vehicle Activity",{"Show Vehicle Activity","Afficher l’activité du véhicule","Mostrar actividad del vehículo","Fahrzeugaktivität anzeigen","Показывать активность транспорта","显示载具活动","車両アクティビティを表示"}},
        {"Live Activity",{"Live Activity","Activité en direct","Actividad en directo","Live-Aktivität","Активность в реальном времени","实时活动","ライブアクティビティ"}},
        {"Custom Presence",{"Custom Presence","Présence personnalisée","Presencia personalizada","Benutzerdefinierte Präsenz","Пользовательский статус","自定义状态","カスタムプレゼンス"}},
        {"Logs",{"Logs","Journaux","Registros","Protokolle","Журналы","日志","ログ"}},
        {"Not connected",{"Not connected","Non connecté","No conectado","Nicht verbunden","Не подключено","未连接","未接続"}},
        {"Not ready",{"Not ready","Pas prêt","No está listo","Nicht bereit","Не готово","未就绪","準備未完了"}},
        {"Enable Live Activity",{"Enable Live Activity","Activer l’activité en direct","Activar actividad en directo","Live-Aktivität aktivieren","Включить активность в реальном времени","启用实时活动","ライブアクティビティを有効化"}},
        {"Show Map Area",{"Show Map Area","Afficher la zone de la carte","Mostrar zona del mapa","Kartenbereich anzeigen","Показывать область карты","显示地图区域","マップエリアを表示"}},
        {"Show Vehicle Activity",{"Show Vehicle Activity","Afficher l’activité du véhicule","Mostrar actividad del vehículo","Fahrzeugaktivität anzeigen","Показывать активность транспорта","显示载具活动","車両アクティビティを表示"}},
        {"Show Mission Status",{"Show Mission Status","Afficher l’état de mission","Mostrar estado de misión","Missionsstatus anzeigen","Показывать статус задания","显示任务状态","ミッション状態を表示"}},
        {"Custom Rich Presence",{"Custom Rich Presence","Présence Discord personnalisée","Presencia personalizada de Discord","Benutzerdefinierte Discord-Präsenz","Настраиваемый статус Discord","自定义 Discord 状态","カスタムDiscordプレゼンス"}},
        {"Customise the Details and State shown in your Discord Rich Presence.",{"Customise the Details and State shown in your Discord Rich Presence.","Personnalisez les détails et l’état affichés dans votre présence Discord.","Personaliza los detalles y el estado de tu presencia de Discord.","Passe Details und Status deiner Discord-Präsenz an.","Настройте подробности и статус, отображаемые в Discord.","自定义 Discord 状态中显示的详细信息和状态。","Discordプレゼンスに表示する詳細とステータスをカスタマイズします。"}},
        {"Enable Custom Presence customisation",{"Enable Custom Presence customisation","Activer la personnalisation de la présence","Activar la personalización de presencia","Anpassung der Präsenz aktivieren","Включить настройку статуса","启用自定义状态","カスタムプレゼンスのカスタマイズを有効化"}},
        {"Details",{"Details","Détails","Detalles","Details","Подробности","详情","詳細"}},
        {"State",{"State","État","Estado","Status","Состояние","状态","ステータス"}},
        {"IMAGE CUSTOMISATION",{"IMAGE CUSTOMISATION","PERSONNALISATION DES IMAGES","PERSONALIZACIÓN DE IMÁGENES","BILDER ANPASSEN","НАСТРОЙКА ИЗОБРАЖЕНИЙ","图像自定义","画像のカスタマイズ"}},
        {"Main Discord image asset",{"Main Discord image asset","Image principale Discord","Imagen principal de Discord","Discord-Hauptbild","Основное изображение Discord","Discord 主图资源","Discordメイン画像アセット"}},
        {"Small Discord image asset (optional)",{"Small Discord image asset (optional)","Petite image Discord (facultatif)","Imagen pequeña de Discord (opcional)","Kleines Discord-Bild (optional)","Маленькое изображение Discord (необязательно)","Discord 小图资源（可选）","Discordサブ画像（任意）"}},
        {"Refresh Discord assets",{"Refresh Discord assets","Actualiser les ressources Discord","Actualizar recursos de Discord","Discord-Assets aktualisieren","Обновить ресурсы Discord","刷新 Discord 资源","Discordアセットを更新"}},
        {"Apply to Discord",{"Apply to Discord","Appliquer à Discord","Aplicar a Discord","Auf Discord anwenden","Применить в Discord","应用到 Discord","Discordに適用"}},
        {"Reset to defaults",{"Reset to defaults","Réinitialiser par défaut","Restablecer valores","Auf Standard zurücksetzen","Сбросить настройки","恢复默认设置","既定値に戻す"}},
        {"Load profile",{"Load profile","Charger un profil","Cargar perfil","Profil laden","Загрузить профиль","加载配置","プロファイルを読み込む"}},
        {"Save profile",{"Save profile","Enregistrer le profil","Guardar perfil","Profil speichern","Сохранить профиль","保存配置","プロファイルを保存"}},
        {"Delete profile",{"Delete profile","Supprimer le profil","Eliminar perfil","Profil löschen","Удалить профиль","删除配置","プロファイルを削除"}},
        {"What's new",{"What's new","Nouveautés","Novedades","Neuigkeiten","Что нового","更新内容","新着情報"}},
        {"Recent background-service events and diagnostics.",{"Recent background-service events and diagnostics.","Événements récents et diagnostics du service en arrière-plan.","Eventos recientes y diagnósticos del servicio en segundo plano.","Letzte Ereignisse und Diagnosen des Hintergrunddienstes.","Последние события и диагностика фоновой службы.","后台服务的近期事件和诊断信息。","バックグラウンドサービスの最近のイベントと診断情報。"}},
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
        {"PAUSED",{"PAUSED","EN PAUSE","EN PAUSA","PAUSIERT","ПАУЗА","已暂停","一時停止"}},
        {"Reset to defaults",{"Reset to defaults","Réinitialiser par défaut","Restablecer valores","Auf Standard zurücksetzen","Сбросить настройки","恢复默认设置","既定値に戻す"}},
        {"Custom presence has been reset to the application defaults.",{"Custom presence has been reset to the application defaults.","La présence personnalisée a été réinitialisée aux valeurs par défaut de l’application.","La presencia personalizada se restableció a los valores predeterminados de la aplicación.","Die benutzerdefinierte Präsenz wurde auf die App-Standards zurückgesetzt.","Пользовательский статус сброшен к настройкам приложения по умолчанию.","自定义状态已恢复为应用默认设置。","カスタムプレゼンスをアプリの既定値に戻しました。"}},
        {"Details and State cannot be empty.",{"Details and State cannot be empty.","Les champs Détails et État ne peuvent pas être vides.","Los campos Detalles y Estado no pueden estar vacíos.","Details und Status dürfen nicht leer sein.","Поля подробностей и состояния не могут быть пустыми.","详情和状态不能为空。","詳細とステータスは空欄にできません。"}},
        {"Preferences",{"Preferences","Préférences","Preferencias","Einstellungen","Параметры","偏好设置","設定"}},
        {"Language",{"Language","Langue","Idioma","Sprache","Язык","语言","言語"}},
        {"Choose the language used throughout the app.",{"Choose the language used throughout the app.","Choisissez la langue de l’application.","Elige el idioma de la aplicación.","Wählen Sie die Sprache der Anwendung.","Выберите язык приложения.","选择应用程序语言。","アプリの表示言語を選択します。"}},
        {"Start with Windows",{"Start with Windows","Démarrer avec Windows","Iniciar con Windows","Mit Windows starten","Запускать с Windows","随 Windows 启动","Windows起動時に実行"}},
        {"Check for updates",{"Check for updates","Rechercher des mises à jour","Buscar actualizaciones","Nach Updates suchen","Проверить обновления","检查更新","更新を確認"}},
        {"Join Alpha",{"Join Alpha","Rejoindre Alpha","Unirse a Alpha","Alpha beitreten","Присоединиться к Alpha","加入 Alpha","Alpha に参加"}},
        {"Alpha is experimental. Joining Alpha is optional; once installed, updates stay on Alpha.",{"Alpha is experimental. Joining Alpha is optional; once installed, updates stay on Alpha.","Alpha est expérimental. La participation est facultative ; une fois installé, les mises à jour restent sur Alpha.","Alpha es experimental. Unirse es opcional; una vez instalado, las actualizaciones permanecen en Alpha.","Alpha ist experimentell. Die Teilnahme ist optional; nach der Installation bleiben Updates auf Alpha.","Alpha — экспериментальная версия. Участие необязательно; после установки обновления остаются в Alpha.","Alpha 为实验版本。加入是可选的；安装后只能接收 Alpha 更新。","Alphaは実験版です。参加は任意ですが、インストール後はAlphaの更新のみ受け取れます。"}},
        {"Alpha selected. Check for updates to install the experimental build.",{"Alpha selected. Check for updates to install the experimental build.","Alpha sélectionné. Recherchez des mises à jour pour installer la version expérimentale.","Alpha seleccionado. Busca actualizaciones para instalar la versión experimental.","Alpha ausgewählt. Suche nach Updates, um den experimentellen Build zu installieren.","Выбрана Alpha. Проверьте обновления, чтобы установить экспериментальную сборку.","已选择 Alpha。检查更新以安装实验版本。","Alphaを選択しました。更新を確認して実験版をインストールしてください。"}},
        {"Alpha channel locked. This installation can only receive newer Alpha builds.",{"Alpha channel locked. This installation can only receive newer Alpha builds.","Canal Alpha verrouillé. Cette installation ne peut recevoir que les nouvelles versions Alpha.","Canal Alpha bloqueado. Esta instalación solo puede recibir versiones Alpha más recientes.","Alpha-Kanal gesperrt. Diese Installation kann nur neuere Alpha-Versionen erhalten.","Канал Alpha заблокирован. Эта установка может получать только более новые сборки Alpha.","Alpha 通道已锁定。此安装只能接收更新的 Alpha 版本。","Alphaチャンネルはロックされています。このインストールでは新しいAlphaビルドのみ受信できます。"}},
        {"Alpha opt-in",{"Alpha opt-in","Inscription à Alpha","Activar Alpha","Alpha beitreten","Подключение Alpha","选择加入 Alpha","Alphaへの参加"}},
        {"Alpha is experimental and may contain bugs. Once Alpha is installed, the updater will only offer newer Alpha builds; returning to Stable or Beta through the updater will not be possible. Continue?",{"Alpha is experimental and may contain bugs. Once Alpha is installed, the updater will only offer newer Alpha builds; returning to Stable or Beta through the updater will not be possible. Continue?","Alpha est expérimental et peut contenir des bugs. Une fois installé, le programme de mise à jour ne proposera que des versions Alpha plus récentes ; le retour vers Stable ou Beta via le programme de mise à jour sera impossible. Continuer ?","Alpha es experimental y puede contener errores. Una vez instalada, el actualizador solo ofrecerá versiones Alpha más recientes; no será posible volver a Stable o Beta mediante el actualizador. ¿Continuar?","Alpha ist experimentell und kann Fehler enthalten. Nach der Installation bietet der Updater nur neuere Alpha-Versionen an; eine Rückkehr zu Stable oder Beta über den Updater ist nicht möglich. Fortfahren?","Alpha — экспериментальная версия, в которой могут быть ошибки. После установки обновлятор будет предлагать только более новые сборки Alpha; вернуться к Stable или Beta через обновлятор будет нельзя. Продолжить?","Alpha 为实验版本，可能包含错误。安装后，更新程序只会提供更新的 Alpha 版本；无法通过更新程序返回 Stable 或 Beta。是否继续？","Alphaは実験版であり、不具合が含まれる場合があります。インストール後、アップデーターは新しいAlphaビルドのみを提示し、StableまたはBetaへ戻すことはできません。続行しますか？"}},
        {"v0.5.5 · Channel identity and updater reliability",{"v0.5.5 · Channel identity and updater reliability","v0.5.5 · Identité du canal et fiabilité du programme de mise à jour","v0.5.5 · Identidad del canal y fiabilidad del actualizador","v0.5.5 · Kanalidentität und Zuverlässigkeit des Updaters","v0.5.5 · Идентификация канала и надёжность обновления","v0.5.5 · 通道识别与更新程序可靠性","v0.5.5 · チャンネル識別とアップデーターの信頼性"}},
        {"Release channel identity now follows the installed package, not a saved update preference. Installing or downgrading to a Stable release switches the update preference to Stable while preserving the rest of your settings. Legacy Stable hotfixes such as v0.5.3-hf1 remain Stable even if an older preference says Beta. The backend and updater use package metadata and version information to distinguish Stable, Beta and Alpha. The Windows build pipeline now embeds the resolved release channel in the Rust services. The updater also refreshes installed package markers when downgrading to older releases. No live GTA VI telemetry is included.",{"Release channel identity now follows the installed package, not a saved update preference. Installing or downgrading to a Stable release switches the update preference to Stable while preserving the rest of your settings. Legacy Stable hotfixes such as v0.5.3-hf1 remain Stable even if an older preference says Beta. The backend and updater use package metadata and version information to distinguish Stable, Beta and Alpha. The Windows build pipeline now embeds the resolved release channel in the Rust services. No live GTA VI telemetry is included.","L’identité du canal dépend désormais du package installé et non d’une ancienne préférence de mise à jour. L’installation ou le retour à une version Stable sélectionne le canal Stable tout en conservant vos autres paramètres. Les anciens correctifs Stable, comme v0.5.3-hf1, restent identifiés comme Stable même si une préférence enregistrée indique Beta. Le backend et le programme de mise à jour utilisent les métadonnées du package et sa version pour distinguer Stable, Beta et Alpha. La chaîne de compilation Windows intègre désormais le canal détecté dans les services Rust. Le programme de mise à jour actualise également les marqueurs du package lors d’un retour à une ancienne version. Aucune télémétrie GTA VI en direct n’est incluse.","La identidad del canal ahora depende del paquete instalado y no de una preferencia de actualización guardada. Al instalar o volver a una versión Stable, el canal de actualización cambia a Stable y se conservan los demás ajustes. Los antiguos hotfixes Stable, como v0.5.3-hf1, siguen identificándose como Stable aunque una preferencia anterior indique Beta. El backend y el actualizador utilizan los metadatos del paquete y la versión para distinguir Stable, Beta y Alpha. El proceso de compilación de Windows ahora incorpora el canal detectado en los servicios Rust. El actualizador también renueva los marcadores del paquete al volver a versiones anteriores. No se incluye telemetría de GTA VI en directo.","Die Kanalidentität richtet sich jetzt nach dem installierten Paket und nicht nach einer gespeicherten Update-Einstellung. Bei der Installation oder Rückkehr zu einer Stable-Version wird der Update-Kanal auf Stable gesetzt, während alle übrigen Einstellungen erhalten bleiben. Ältere Stable-Hotfixes wie v0.5.3-hf1 bleiben auch dann Stable, wenn eine gespeicherte Einstellung noch Beta angibt. Backend und Updater verwenden Paketmetadaten und Versionsinformationen zur Unterscheidung von Stable, Beta und Alpha. Der Windows-Buildprozess hinterlegt den ermittelten Kanal jetzt auch in den Rust-Diensten. Beim Downgrade auf ältere Versionen aktualisiert der Updater außerdem die Paketmarker. Live-GTA-VI-Telemetrie ist nicht enthalten.","Идентификатор канала теперь определяется установленным пакетом, а не сохранённой настройкой обновлений. При установке или откате на Stable канал обновлений переключается на Stable, остальные настройки сохраняются. Старые исправления Stable, например v0.5.3-hf1, остаются Stable, даже если в прежней настройке указан Beta. Backend и обновлятор используют метаданные пакета и сведения о версии для различения Stable, Beta и Alpha. Конвейер сборки Windows теперь встраивает определённый канал в службы Rust. При откате на более старые версии обновлятор также обновляет маркеры установленного пакета. Телеметрия GTA VI в реальном времени не добавлена.","通道身份现在由已安装的软件包决定，而不是由保存的更新偏好决定。安装或回退到 Stable 版本时，更新通道会切换为 Stable，同时保留其他设置。即使旧设置仍标记为 Beta，v0.5.3-hf1 等旧 Stable 热修复版本也会继续识别为 Stable。后端和更新程序会使用软件包元数据及版本信息区分 Stable、Beta 和 Alpha。Windows 构建流程现在也会将解析出的通道嵌入 Rust 服务。回退到较旧版本时，更新程序也会刷新已安装软件包的标记。本次不包含 GTA VI 实时遥测。","チャンネルの識別は保存済みの更新設定ではなく、インストールされたパッケージに基づくようになりました。Stable版をインストールまたはダウングレードすると、ほかの設定を保持したまま更新チャンネルもStableに切り替わります。v0.5.3-hf1などの旧Stableホットフィックスは、保存済みの設定がBetaでもStableとして識別されます。バックエンドとアップデーターはパッケージのメタデータとバージョン情報を使ってStable、Beta、Alphaを区別します。Windowsのビルド工程では、判定されたチャンネルがRustサービスにも埋め込まれるようになりました。旧バージョンへダウングレードする際、アップデーターはインストール済みパッケージのマーカーも更新します。GTA VIのリアルタイムテレメトリーは含まれません。"}},
        {"v0.5.4 · Game Session and Alpha updater",{"v0.5.4 · Game Session and Alpha updater","v0.5.4 · Session de jeu et mise à jour Alpha","v0.5.4 · Sesión de juego y actualizador Alpha","v0.5.4 · Spielsitzung und Alpha-Updater","v0.5.4 · Игровая сессия и обновление Alpha","v0.5.4 · 游戏会话与 Alpha 更新程序","v0.5.4 · ゲームセッションとAlphaアップデーター"}},
        {"Refined the Game Session layout and status hierarchy. Added a deliberate Alpha opt-in for Stable users. Alpha releases are separate from Stable and Beta; once Alpha is installed, updates are restricted to newer Alpha builds. The backend and updater helper block Alpha-to-Stable/Beta switches and Alpha downgrades. Existing Stable/Beta update paths remain available. No live GTA VI telemetry is included.",{"Refined the Game Session layout and status hierarchy. Added a deliberate Alpha opt-in for Stable users. Alpha releases are separate from Stable and Beta; once Alpha is installed, updates are restricted to newer Alpha builds. The backend and updater helper block Alpha-to-Stable/Beta switches and Alpha downgrades. Existing Stable/Beta update paths remain available. No live GTA VI telemetry is included.","La présentation de la session de jeu et la hiérarchie des statuts ont été améliorées. Les utilisateurs Stable peuvent choisir explicitement de rejoindre Alpha. Les versions Alpha sont séparées de Stable et Beta ; une fois Alpha installé, seules les versions Alpha plus récentes sont proposées. Le backend et le programme de mise à jour bloquent le retour d’Alpha vers Stable/Beta ainsi que les rétrogradations Alpha. Les parcours Stable/Beta existants sont conservés. Aucune télémétrie GTA VI en direct n’est incluse.","Se mejoraron el diseño de la sesión de juego y la jerarquía de estados. Los usuarios de Stable pueden elegir explícitamente unirse a Alpha. Las versiones Alpha están separadas de Stable y Beta; una vez instalada Alpha, solo se ofrecen versiones Alpha más recientes. El backend y el actualizador bloquean el cambio de Alpha a Stable/Beta y las instalaciones de versiones Alpha anteriores. Se mantienen los flujos existentes de Stable/Beta. No se incluye telemetría de GTA VI en directo.","Das Layout der Spielsitzung und die Statushierarchie wurden verbessert. Stable-Nutzer können Alpha ausdrücklich aktivieren. Alpha-Releases sind von Stable und Beta getrennt; nach der Installation von Alpha werden nur neuere Alpha-Versionen angeboten. Backend und Updater verhindern den Wechsel von Alpha zu Stable/Beta sowie Alpha-Downgrades. Die bestehenden Stable/Beta-Updatepfade bleiben erhalten. Live-GTA-VI-Telemetrie ist nicht enthalten.","Улучшены макет игровой сессии и иерархия статусов. Пользователи Stable могут явно подключиться к Alpha. Выпуски Alpha отделены от Stable и Beta; после установки Alpha предлагаются только более новые сборки Alpha. Backend и обновлятор блокируют переход с Alpha на Stable/Beta и откат Alpha. Существующие пути обновления Stable/Beta сохранены. Телеметрия GTA VI в реальном времени не добавлена.","优化了游戏会话布局和状态层级。Stable 用户现在可以主动选择加入 Alpha。Alpha 版本与 Stable 和 Beta 分开；安装 Alpha 后，只能更新到更新的 Alpha 版本。后端和更新程序会阻止从 Alpha 切换到 Stable/Beta，也会阻止 Alpha 降级。现有 Stable/Beta 更新流程保持不变。本次不包含 GTA VI 实时遥测。","ゲームセッションのレイアウトとステータスの階層を改善しました。Stableユーザーは明示的にAlphaへ参加できます。AlphaリリースはStableおよびBetaと分離され、インストール後は新しいAlphaビルドのみ更新できます。バックエンドとアップデーターはAlphaからStable/Betaへの切り替えとAlphaのダウングレードを拒否します。既存のStable/Beta更新経路は維持されています。GTA VIのリアルタイムテレメトリーは含まれません。"}},
        {"Check what Discord displays while VODKA is running.",{"Control what Discord displays while VODKA is running.","Contrôlez ce que Discord affiche lorsque VODKA fonctionne.","Controla lo que muestra Discord mientras VODKA está en ejecución.","Steuere die Discord-Anzeige, während VODKA läuft.","Управляйте отображением Discord во время работы VODKA.","控制 VODKA 运行时 Discord 显示的内容。","VODKA実行中にDiscordに表示する内容を管理します。"}},
        {"What's new",{"What's new","Nouveautés","Novedades","Neuigkeiten","Что нового","更新内容","更新内容"}},
        {"APP READY",{"APP READY","APPLICATION PRÊTE","APLICACIÓN LISTA","APP BEREIT","ПРИЛОЖЕНИЕ ГОТОВО","应用已就绪","アプリ準備完了"}},
        {"Waiting for game",{"Waiting for game","En attente du jeu","Esperando al juego","Warte auf Spiel","Ожидание игры","等待游戏","ゲーム待機中"}},
        {"Game detected",{"Game detected","Jeu détecté","Juego detectado","Spiel erkannt","Игра обнаружена","已检测到游戏","ゲームを検出"}},
        {"Session monitoring active",{"Session monitoring active","Surveillance de session active","Supervisión de sesión activa","Sitzungsüberwachung aktiv","Мониторинг активен","会话监控已启动","セッション監視中"}},
        {"Custom Presence",{"Custom Presence","Présence personnalisée","Presencia personalizada","Benutzerdefinierte Präsenz","Пользовательский статус","自定义状态","カスタムプレゼンス"}},
        {"Custom Rich Presence",{"Custom Rich Presence","Présence Discord personnalisée","Presencia personalizada de Discord","Benutzerdefinierte Discord-Präsenz","Настраиваемый статус Discord","自定义 Discord 状态","カスタムDiscordプレゼンス"}},
 
        {"Enable Custom Presence customisation",{"Enable Custom Presence customisation","Activer la personnalisation de la présence","Activar la personalización de presencia","Custom Presence-Anpassung aktivieren","Включить настройку статуса","启用自定义状态","カスタムプレゼンスのカスタマイズを有効化"}},
        {"When disabled, GTA RichP uses its original default Discord activity and ignores all custom text and images.",{"When disabled, GTA RichP uses its original default Discord activity and ignores all custom text and images.","Lorsque cette option est désactivée, GTA RichP utilise son activité Discord d’origine et ignore tous les textes et images personnalisés.","Cuando está desactivado, GTA RichP usa su actividad original de Discord e ignora los textos e imágenes personalizados.","Wenn deaktiviert, verwendet GTA RichP die ursprüngliche Discord-Aktivität und ignoriert alle benutzerdefinierten Texte und Bilder.","Если отключено, GTA RichP использует исходную активность Discord и игнорирует пользовательский текст и изображения.","禁用后，GTA RichP 将使用原始默认 Discord 活动，并忽略所有自定义文字和图片。","無効にすると、GTA RichPは元の既定Discordアクティビティを使用し、カスタムテキストと画像を無視します。"}},
        {"Custom Presence customisation is enabled.",{"Custom Presence customisation is enabled.","La personnalisation de la présence est activée.","La personalización de presencia está activada.","Custom Presence-Anpassung ist aktiviert.","Настройка статуса включена.","自定义状态已启用。","カスタムプレゼンスのカスタマイズが有効です。"}},
        {"Original default Discord activity restored.",{"Original default Discord activity restored.","L’activité Discord d’origine a été restaurée.","Se restauró la actividad original de Discord.","Ursprüngliche Discord-Aktivität wiederhergestellt.","Исходная активность Discord восстановлена.","已恢复原始默认 Discord 活动。","元の既定Discordアクティビティに戻しました。"}},
        {"TEXT CONTENT",{"TEXT CONTENT","CONTENU TEXTUEL","CONTENIDO DE TEXTO","TEXTINHALT","ТЕКСТ","文本内容","テキスト内容"}},
        {"IMAGE CUSTOMISATION",{"IMAGE CUSTOMISATION","PERSONNALISATION DES IMAGES","PERSONALIZACIÓN DE IMÁGENES","BILDER ANPASSEN","НАСТРОЙКА ИЗОБРАЖЕНИЙ","图片自定义","画像のカスタマイズ"}},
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

        {"CUSTOM PRESENCE  /  DISCORD ACTIVITY",{"CUSTOM PRESENCE  /  DISCORD ACTIVITY","PRÉSENCE PERSONNALISÉE  /  ACTIVITÉ DISCORD","PRESENCIA PERSONALIZADA  /  ACTIVIDAD DE DISCORD","BENUTZERDEFINIERTE PRÄSENZ  /  DISCORD-AKTIVITÄT","ПОЛЬЗОВАТЕЛЬСКИЙ СТАТУС  /  АКТИВНОСТЬ DISCORD","自定义状态  /  DISCORD 活动","カスタムプレゼンス  /  DISCORDアクティビティ"}},
        {"Customise the Details and State shown in your Discord Rich Presence.",{"Customise the Details and State shown in your Discord Rich Presence.","Personnalisez les détails et l’état affichés dans votre présence Discord.","Personaliza los detalles y el estado que aparecen en tu presencia de Discord.","Passe Details und Status deiner Discord-Präsenz an.","Настройте подробности и состояние, отображаемые в Discord.","自定义 Discord 状态中显示的详情和状态。","Discordプレゼンスに表示する詳細とステータスをカスタマイズします。"}},
        {"Changes are applied to the live Discord activity while the game is detected.",{"Changes are applied to the live Discord activity while the game is detected.","Les modifications sont appliquées à l’activité Discord lorsque le jeu est détecté.","Los cambios se aplican a la actividad de Discord cuando se detecta el juego.","Änderungen werden bei erkanntem Spiel direkt auf die Discord-Aktivität angewendet.","Изменения применяются к активности Discord, когда обнаружена игра.","检测到游戏时，更改会应用到实时 Discord 活动。","ゲーム検出中、変更はDiscordアクティビティに反映されます。"}},
        {"Profile name",{"Profile name","Nom du profil","Nombre del perfil","Profilname","Название профиля","配置文件名称","プロファイル名"}},
        {"Profile loaded. Apply to Discord to publish these changes.",{"Profile loaded. Apply to Discord to publish these changes.","Profil chargé. Appliquez-le à Discord pour publier ces modifications.","Perfil cargado. Aplica los cambios a Discord para publicarlos.","Profil geladen. Wende die Änderungen auf Discord an, um sie zu veröffentlichen.","Профиль загружен. Примените изменения в Discord, чтобы опубликовать их.","配置文件已加载。应用到 Discord 以发布这些更改。","プロファイルを読み込みました。Discordに適用して変更を反映してください。"}},
        {"Delete this saved profile?",{"Delete this saved profile?","Supprimer ce profil enregistré ?","¿Eliminar este perfil guardado?","Dieses gespeicherte Profil löschen?","Удалить этот сохранённый профиль?","删除此保存的配置文件？","この保存済みプロファイルを削除しますか？"}},
        {"Recent application, background-service and updater diagnostics.",{"Recent application, background-service and updater diagnostics.","Événements récents et diagnostics de l’application, du service en arrière-plan et du programme de mise à jour.","Eventos recientes y diagnósticos de la aplicación, el servicio en segundo plano y el actualizador.","Aktuelle Ereignisse und Diagnosen der Anwendung, des Hintergrunddienstes und des Updaters.","Последние события и диагностика приложения, фоновой службы и программы обновления.","应用程序、后台服务和更新程序的近期事件与诊断信息。","アプリ、バックグラウンドサービス、アップデーターの最近のイベントと診断。"}},
        {"Profile name",{"Profile name","Nom du profil","Nombre del perfil","Profilname","Название профиля","配置文件名称","プロファイル名"}},
        {"Delete this saved profile?",{"Delete this saved profile?","Supprimer ce profil enregistré ?","¿Eliminar este perfil guardado?","Dieses gespeicherte Profil löschen?","Удалить этот сохранённый профиль?","删除此保存的配置文件？","この保存済みプロファイルを削除しますか？"}},
        {"The selected profile could not be found.",{"The selected profile could not be found.","Le profil sélectionné est introuvable.","No se encontró el perfil seleccionado.","Das ausgewählte Profil wurde nicht gefunden.","Выбранный профиль не найден.","找不到所选配置文件。","選択したプロファイルが見つかりません。"}},
        {"Profile name must contain 1 to 40 characters.",{"Profile name must contain 1 to 40 characters.","Le nom du profil doit contenir entre 1 et 40 caractères.","El nombre del perfil debe tener entre 1 y 40 caracteres.","Der Profilname muss 1 bis 40 Zeichen enthalten.","Имя профиля должно содержать от 1 до 40 символов.","配置文件名称必须为 1 到 40 个字符。","プロファイル名は1～40文字にしてください。"}},
        {"Details and State must each be 128 characters or fewer.",{"Details and State must each be 128 characters or fewer.","Les détails et l’état ne doivent pas dépasser 128 caractères chacun.","Los detalles y el estado no deben superar los 128 caracteres cada uno.","Details und Status dürfen jeweils höchstens 128 Zeichen enthalten.","Подробности и состояние не должны превышать 128 символов каждое.","详情和状态各不得超过 128 个字符。","詳細とステータスはそれぞれ128文字以内にしてください。"}},
        {"Could not access saved profiles.",{"Could not access saved profiles.","Impossible d’accéder aux profils enregistrés.","No se pudo acceder a los perfiles guardados.","Auf gespeicherte Profile konnte nicht zugegriffen werden.","Не удалось получить доступ к сохранённым профилям.","无法访问已保存的配置文件。","保存済みプロファイルにアクセスできません。"}},
        {"Update channel",{"Update channel","Canal de mise à jour","Canal de actualización","Update-Kanal","Канал обновлений","更新通道","更新チャンネル"}},
        {"Beta channel selected. Preview releases will be offered.",{"Beta channel selected. Preview releases will be offered.","Canal Beta sélectionné. Les versions de préversion seront proposées.","Canal Beta seleccionado. Se ofrecerán versiones preliminares.","Beta-Kanal ausgewählt. Vorabversionen werden angeboten.","Выбран канал Beta. Будут предлагаться предварительные версии.","已选择 Beta 通道。将提供预览版本。","Betaチャンネルを選択しました。プレビュー版が提供されます。"}},
        {"Stable channel selected.",{"Stable channel selected.","Canal Stable sélectionné.","Canal Stable seleccionado.","Stable-Kanal ausgewählt.","Выбран канал Stable.","已选择 Stable 通道。","Stableチャンネルを選択しました。"}},
        {"Version installer",{"Version installer","Programme d’installation de version","Instalador de versión","Versionsinstaller","Установщик версии","版本安装程序","バージョンインストーラー"}},
        {"This may replace your current version. Your settings will be preserved.",{"This may replace your current version. Your settings will be preserved.","Cela peut remplacer votre version actuelle. Vos paramètres seront conservés.","Esto puede reemplazar tu versión actual. Se conservará tu configuración.","Dies kann deine aktuelle Version ersetzen. Deine Einstellungen bleiben erhalten.","Это может заменить текущую версию. Ваши настройки будут сохранены.","这可能会替换当前版本。您的设置将被保留。","現在のバージョンが置き換えられる場合があります。設定は保持されます。"}},
        {"Could not enable Start with Windows",{"Could not enable Start with Windows","Impossible d’activer le démarrage avec Windows","No se pudo activar el inicio con Windows","Autostart mit Windows konnte nicht aktiviert werden","Не удалось включить запуск с Windows","无法启用 Windows 启动","Windows起動時の実行を有効にできませんでした"}},
        {"Could not disable Start with Windows",{"Could not disable Start with Windows","Impossible de désactiver le démarrage avec Windows","No se pudo desactivar el inicio con Windows","Autostart mit Windows konnte nicht deaktiviert werden","Не удалось отключить запуск с Windows","无法禁用 Windows 启动","Windows起動時の実行を無効にできませんでした"}},
        {"GTA RichP will start when you sign in to Windows.",{"GTA RichP will start when you sign in to Windows.","GTA RichP démarrera lorsque vous ouvrirez votre session Windows.","GTA RichP se iniciará al iniciar sesión en Windows.","GTA RichP wird beim Anmelden bei Windows gestartet.","GTA RichP будет запускаться при входе в Windows.","登录 Windows 时将启动 GTA RichP。","Windowsへのサインイン時にGTA RichPが起動します。"}},
        {"GTA RichP will no longer start automatically with Windows.",{"GTA RichP will no longer start automatically with Windows.","GTA RichP ne démarrera plus automatiquement avec Windows.","GTA RichP ya no se iniciará automáticamente con Windows.","GTA RichP wird nicht mehr automatisch mit Windows gestartet.","GTA RichP больше не будет запускаться вместе с Windows.","GTA RichP 将不再随 Windows 自动启动。","GTA RichPはWindows起動時に自動実行されなくなります。"}},
        {"Refresh logs",{"Refresh logs","Actualiser les journaux","Actualizar registros","Protokolle aktualisieren","Обновить журналы","刷新日志","ログを更新"}},
        {"No backend events have been recorded yet.",{"No backend events have been recorded yet.","Aucun événement du service n’a encore été enregistré.","Todavía no se han registrado eventos del servicio.","Es wurden noch keine Backend-Ereignisse aufgezeichnet.","События фоновой службы ещё не записывались.","尚未记录后台服务事件。","バックエンドイベントはまだ記録されていません。"}},
        {"Select an older version",{"Select an older version","Sélectionner une ancienne version","Seleccionar una versión anterior","Ältere Version auswählen","Выберите предыдущую версию","选择旧版本","以前のバージョンを選択"}},
        {"Load versions",{"Load versions","Charger les versions","Cargar versiones","Versionen laden","Загрузить версии","加载版本","バージョンを読み込む"}},
        {"Install selected version",{"Install selected version","Installer la version sélectionnée","Instalar la versión seleccionada","Ausgewählte Version installieren","Установить выбранную версию","安装所选版本","選択したバージョンをインストール"}},
        {"No downloadable releases are available.",{"No downloadable releases are available.","Aucune version téléchargeable n’est disponible.","No hay versiones descargables disponibles.","Keine herunterladbaren Versionen verfügbar.","Нет доступных версий для загрузки.","没有可下载的发行版本。","ダウンロード可能なリリースはありません。"}},
        {"Select a release, then choose Install.",{"Select a release, then choose Install.","Sélectionnez une version, puis cliquez sur Installer.","Selecciona una versión y después elige Instalar.","Wähle eine Version und anschließend Installieren.","Выберите выпуск, затем нажмите «Установить».","选择一个版本，然后点击安装。","リリースを選択し、インストールを選んでください。"}},
        {"Main Discord image asset",{"Main Discord image asset","Image principale Discord","Imagen principal de Discord","Discord-Hauptbild","Основное изображение Discord","Discord 主图片","Discordメイン画像"}},
        {"Select or enter an asset key",{"Select or enter an asset key","Sélectionnez ou saisissez une clé d’image","Selecciona o introduce una clave de imagen","Bildschlüssel auswählen oder eingeben","Выберите или введите ключ изображения","选择或输入图片资源键","アセットキーを選択または入力"}},
        {"Choose an uploaded Discord asset or enter its key manually. Leave empty to use the default GTA VI image.",{"Choose an uploaded Discord asset or enter its key manually. Leave empty to use the default GTA VI image.","Choisissez une image téléversée sur Discord ou saisissez sa clé. Laissez vide pour utiliser l’image GTA VI par défaut.","Elige una imagen subida a Discord o introduce su clave. Déjalo vacío para usar la imagen predeterminada de GTA VI.","Wähle ein auf Discord hochgeladenes Bild oder gib den Bildschlüssel ein. Leer lassen, um das GTA-VI-Standardbild zu verwenden.","Выберите загруженное в Discord изображение или введите его ключ. Оставьте пустым, чтобы использовать изображение GTA VI по умолчанию.","选择已上传到 Discord 的图片或手动输入资源键。留空则使用默认 GTA VI 图片。","Discordにアップロードした画像を選択するか、キーを入力してください。空欄の場合はGTA VIの既定画像を使用します。"}},
        {"Small Discord image asset (optional)",{"Small Discord image asset (optional)","Petite image Discord (facultative)","Imagen pequeña de Discord (opcional)","Kleines Discord-Bild (optional)","Маленькое изображение Discord (необязательно)","Discord 小图片（可选）","Discordの小さい画像（任意）"}},
        {"Select or enter a key; empty hides the image",{"Select or enter a key; empty hides the image","Sélectionnez ou saisissez une clé ; vide pour masquer l’image","Selecciona o introduce una clave; vacío oculta la imagen","Schlüssel auswählen oder eingeben; leer blendet das Bild aus","Выберите или введите ключ; пустое значение скрывает изображение","选择或输入资源键；留空则隐藏图片","キーを選択または入力してください。空欄の場合は画像を非表示にします"}},
        {"Optional secondary image shown in the lower-right corner of your Discord activity.",{"Optional secondary image shown in the lower-right corner of your Discord activity.","Image secondaire facultative affichée en bas à droite de votre activité Discord.","Imagen secundaria opcional que aparece en la esquina inferior derecha de tu actividad de Discord.","Optionales Zweitbild unten rechts in deiner Discord-Aktivität.","Дополнительное изображение в правом нижнем углу активности Discord.","显示在 Discord 活动右下角的可选辅助图片。","Discordアクティビティの右下に表示する任意のサブ画像です。"}},
        {"Refresh Discord assets",{"Refresh Discord assets","Actualiser les images Discord","Actualizar imágenes de Discord","Discord-Bilder aktualisieren","Обновить изображения Discord","刷新 Discord 图片","Discordアセットを更新"}},
        {"Refresh to load images uploaded to your Discord application.",{"Refresh to load images uploaded to your Discord application.","Actualisez pour charger les images téléversées dans votre application Discord.","Actualiza para cargar las imágenes subidas a tu aplicación de Discord.","Aktualisieren, um Bilder zu laden, die in deine Discord-Anwendung hochgeladen wurden.","Обновите список, чтобы загрузить изображения, добавленные в приложение Discord.","刷新以加载上传到 Discord 应用的图片。","更新してDiscordアプリにアップロードした画像を読み込みます。"}},
        {"Main image hover text (optional)",{"Main image hover text (optional)","Texte au survol de l’image principale (facultatif)","Texto al pasar el cursor sobre la imagen principal (opcional)","Tooltip für das Hauptbild (optional)","Текст при наведении на основное изображение (необязательно)","主图片悬停提示文字（可选）","メイン画像のホバーテキスト（任意）"}},
        {"Small image hover text (optional)",{"Small image hover text (optional)","Texte au survol de la petite image (facultatif)","Texto al pasar el cursor sobre la imagen pequeña (opcional)","Tooltip für das kleine Bild (optional)","Текст при наведении на маленькое изображение (необязательно)","小图片悬停提示文字（可选）","小さい画像のホバーテキスト（任意）"}},
        {"Default: Grand Theft Auto VI",{"Default: Grand Theft Auto VI","Par défaut : Grand Theft Auto VI","Predeterminado: Grand Theft Auto VI","Standard: Grand Theft Auto VI","По умолчанию: Grand Theft Auto VI","默认：Grand Theft Auto VI","既定：Grand Theft Auto VI"}},
        {"These messages appear when someone hovers over each image in Discord. Leave either field empty to use the default game title.",{"These messages appear when someone hovers over each image in Discord. Leave either field empty to use the default game title.","Ces textes s’affichent au survol de chaque image dans Discord. Laissez un champ vide pour utiliser le titre du jeu par défaut.","Estos textos aparecen al pasar el cursor sobre cada imagen en Discord. Deja un campo vacío para usar el título predeterminado del juego.","Diese Texte erscheinen, wenn jemand in Discord mit der Maus über ein Bild fährt. Leer lassen, um den Standard-Spieltitel zu verwenden.","Эти сообщения отображаются при наведении на изображения в Discord. Оставьте поле пустым, чтобы использовать название игры по умолчанию.","这些文字会在鼠标悬停于 Discord 图片上时显示。留空则使用默认游戏名称。","Discordで画像にカーソルを合わせると表示されます。空欄の場合は既定のゲーム名を使用します。"}},
        {"Loading Discord application assets...",{"Loading Discord application assets...","Chargement des images de l’application Discord...","Cargando imágenes de la aplicación de Discord...","Discord-Anwendungsbilder werden geladen...","Загрузка изображений приложения Discord...","正在加载 Discord 应用图片...","Discordアプリのアセットを読み込んでいます..."}},
        {"No uploaded image assets found. Upload assets in Discord Developer Portal, then refresh; manual keys are still supported.",{"No uploaded image assets found. Upload assets in Discord Developer Portal, then refresh; manual keys are still supported.","Aucune image téléversée trouvée. Ajoutez des images dans le portail développeur Discord, puis actualisez. La saisie manuelle reste possible.","No se encontraron imágenes. Sube imágenes en el Portal de Desarrolladores de Discord y actualiza; también puedes introducir claves manualmente.","Keine hochgeladenen Bilder gefunden. Lade Bilder im Discord Developer Portal hoch und aktualisiere. Manuelle Schlüssel sind weiterhin möglich.","Загруженные изображения не найдены. Добавьте их в Discord Developer Portal и обновите список. Можно также ввести ключ вручную.","未找到已上传的图片。请在 Discord 开发者门户上传图片后刷新；仍可手动输入资源键。","アップロード済み画像がありません。Discord Developer Portalで画像をアップロードして更新してください。キーの手入力も可能です。"}},
        {"Loaded %1 Discord image asset(s).",{"Loaded %1 Discord image asset(s).","%1 image(s) Discord chargée(s).","Se cargaron %1 imágenes de Discord.","%1 Discord-Bild(er) geladen.","Загружено изображений Discord: %1.","已加载 %1 个 Discord 图片资源。","Discordアセットを%1件読み込みました。"}},
        {"Image asset keys must be 256 characters or fewer.",{"Image asset keys must be 256 characters or fewer.","Les clés d’image ne doivent pas dépasser 256 caractères.","Las claves de imagen no pueden superar los 256 caracteres.","Bildschlüssel dürfen höchstens 256 Zeichen lang sein.","Ключи изображений должны содержать не более 256 символов.","图片资源键不得超过 256 个字符。","アセットキーは256文字以内にしてください。"}},
        {"Image hover text must be 128 characters or fewer.",{"Image hover text must be 128 characters or fewer.","Le texte au survol ne doit pas dépasser 128 caractères.","El texto al pasar el cursor no puede superar los 128 caracteres.","Tooltip-Text darf höchstens 128 Zeichen lang sein.","Текст при наведении должен содержать не более 128 символов.","悬停提示文字不得超过 128 个字符。","ホバーテキストは128文字以内にしてください。"}},
        {"Recent background-service events and diagnostics.",{"Recent background-service events and diagnostics.","Événements récents et diagnostics du service en arrière-plan.","Eventos recientes y diagnósticos del servicio en segundo plano.","Aktuelle Ereignisse und Diagnosen des Hintergrunddienstes.","Последние события и диагностика фоновой службы.","后台服务的近期事件和诊断信息。","バックグラウンドサービスの最近のイベントと診断。"}},
        {"LIVE ACTIVITY  /  BETA",{"LIVE ACTIVITY  /  BETA","ACTIVITÉ EN DIRECT  /  BETA","ACTIVIDAD EN DIRECTO  /  BETA","LIVE-AKTIVITÄT  /  BETA","АКТИВНОСТЬ В РЕАЛЬНОМ ВРЕМЕНИ  /  BETA","实时活动  /  BETA","ライブアクティビティ  /  BETA"}},
        {"Automatic game activity uses supported telemetry when available. Custom Presence takes priority while enabled.",{"Automatic game activity uses supported telemetry when available. Custom Presence takes priority while enabled.","L’activité automatique utilise la télémétrie prise en charge lorsqu’elle est disponible. Custom Presence reste prioritaire lorsqu’elle est activée.","La actividad automática utiliza la telemetría compatible cuando está disponible. Custom Presence tiene prioridad mientras esté activada.","Die automatische Spielaktivität nutzt verfügbare unterstützte Telemetriedaten. Custom Presence hat Vorrang, solange sie aktiviert ist.","Автоматическая игровая активность использует поддерживаемую телеметрию, когда она доступна. При включённом Custom Presence имеет приоритет.","有可用的受支持遥测数据时，自动游戏活动将使用这些数据。启用 Custom Presence 时，它优先显示。","対応するテレメトリーが利用可能な場合、自動ゲームアクティビティに使用します。Custom Presenceが有効な間はそちらが優先されます。"}},
        {"Custom Presence overrides Live Activity whenever Custom Presence is enabled.",{"Custom Presence overrides Live Activity whenever Custom Presence is enabled.","Custom Presence remplace Live Activity lorsqu’elle est activée.","Custom Presence sustituye a Live Activity cuando está activada.","Custom Presence hat Vorrang vor Live Activity, solange sie aktiviert ist.","При включённом Custom Presence имеет приоритет над Live Activity.","启用 Custom Presence 后，它将覆盖 Live Activity。","Custom Presenceが有効な場合、Live Activityより優先されます。"}},
        {"TELEMETRY CONNECTION",{"TELEMETRY CONNECTION","CONNEXION DE TÉLÉMÉTRIE","CONEXIÓN DE TELEMETRÍA","TELEMETRIEVERBINDUNG","ПОДКЛЮЧЕНИЕ ТЕЛЕМЕТРИИ","遥测连接","テレメトリー接続"}},
        {"Waiting for compatible game telemetry",{"Waiting for compatible game telemetry","En attente de télémétrie de jeu compatible","Esperando telemetría de juego compatible","Warte auf kompatible Spieltelemetrie","Ожидание совместимой игровой телеметрии","正在等待兼容的游戏遥测数据","対応するゲームテレメトリーを待機中"}},
        {"The current integration reports player availability and on-foot or in-vehicle state. Map area and mission details are not yet available.",{"The current integration reports player availability and on-foot or in-vehicle state. Map area and mission details are not yet available.","L’intégration actuelle indique la disponibilité du joueur et s’il est à pied ou dans un véhicule. La zone de la carte et les détails de mission ne sont pas encore disponibles.","La integración actual informa de la disponibilidad del jugador y de si está a pie o en un vehículo. La zona del mapa y los detalles de las misiones aún no están disponibles.","Die aktuelle Integration meldet die Spieler-Verfügbarkeit sowie, ob man zu Fuß oder in einem Fahrzeug unterwegs ist. Kartenbereich und Missionsdetails sind noch nicht verfügbar.","Текущая интеграция сообщает о доступности игрока и о том, находится ли он пешком или в автомобиле. Область карты и сведения о заданиях пока недоступны.","当前集成会报告玩家是否可用，以及玩家处于步行还是乘车状态。地图区域和任务详情目前尚不可用。","現在の連携機能はプレイヤーの状態と徒歩・車両の状態を報告します。マップエリアとミッション情報にはまだ対応していません。"}},
        {"Discord Rich Presence",{"Discord Rich Presence","Rich Presence Discord","Rich Presence de Discord","Discord Rich Presence","Discord Rich Presence","Discord Rich Presence","Discord Rich Presence"}},
        {"Coming soon 0.6",{"Coming soon 0.6","Bientôt disponible 0.6","Próximamente 0.6","Demnächst verfügbar 0.6","Скоро — 0.6","即将推出 0.6","近日公開 0.6"}},
        {"Checking…",{"Checking…","Vérification…","Comprobando…","Wird geprüft…","Проверка…","正在检查…","確認中…"}},
        {"Customise the Details and State shown in your Discord Rich Presence.",{"Customise the Details and State shown in your Discord Rich Presence.","Personnalisez les détails et l’état affichés dans votre Rich Presence Discord.","Personaliza los detalles y el estado que se muestran en tu Rich Presence de Discord.","Passe die in deiner Discord Rich Presence angezeigten Details und Status an.","Настройте подробности и состояние, отображаемые в Discord Rich Presence.","自定义 Discord Rich Presence 中显示的详细信息和状态。","Discord Rich Presenceに表示する詳細とステータスをカスタマイズします。"}},
        {"When disabled, GTA RichP uses its original default Discord activity and ignores all custom text and images.",{"When disabled, GTA RichP uses its original default Discord activity and ignores all custom text and images.","Lorsqu’elle est désactivée, GTA RichP utilise l’activité Discord par défaut et ignore les textes et images personnalisés.","Cuando está desactivada, GTA RichP utiliza la actividad predeterminada de Discord e ignora los textos e imágenes personalizados.","Wenn deaktiviert, verwendet GTA RichP die ursprüngliche Discord-Standardaktivität und ignoriert eigene Texte und Bilder.","Если отключено, GTA RichP использует стандартную активность Discord и игнорирует пользовательский текст и изображения.","禁用后，GTA RichP 将使用原始 Discord 默认活动，并忽略所有自定义文字和图片。","無効にすると、GTA RichPはDiscordの既定アクティビティを使用し、カスタムテキストと画像を無視します。"}},
        {"TEXT CONTENT",{"TEXT CONTENT","CONTENU TEXTUEL","CONTENIDO DE TEXTO","TEXTINHALT","ТЕКСТОВОЕ СОДЕРЖИМОЕ","文本内容","テキスト内容"}},
        {"Enter your Discord activity details",{"Enter your Discord activity details","Saisissez les détails de votre activité Discord","Introduce los detalles de tu actividad de Discord","Details deiner Discord-Aktivität eingeben","Введите подробности активности Discord","输入 Discord 活动详情","Discordアクティビティの詳細を入力"}},
        {"Enter your Discord activity state",{"Enter your Discord activity state","Saisissez l’état de votre activité Discord","Introduce el estado de tu actividad de Discord","Status deiner Discord-Aktivität eingeben","Введите состояние активности Discord","输入 Discord 活动状态","Discordアクティビティの状態を入力"}},
        {"Main image hover text (optional)",{"Main image hover text (optional)","Texte au survol de l’image principale (facultatif)","Texto al pasar el cursor sobre la imagen principal (opcional)","Tooltip für das Hauptbild (optional)","Текст при наведении на основное изображение (необязательно)","主图片悬停提示文字（可选）","メイン画像のホバーテキスト（任意）"}},
        {"Small image hover text (optional)",{"Small image hover text (optional)","Texte au survol de la petite image (facultatif)","Texto al pasar el cursor sobre la imagen pequeña (opcional)","Tooltip für das kleine Bild (optional)","Текст при наведении на маленькое изображение (необязательно)","小图片悬停提示文字（可选）","小さい画像のホバーテキスト（任意）"}},
        {"Default: Grand Theft Auto VI",{"Default: Grand Theft Auto VI","Par défaut : Grand Theft Auto VI","Predeterminado: Grand Theft Auto VI","Standard: Grand Theft Auto VI","По умолчанию: Grand Theft Auto VI","默认：Grand Theft Auto VI","既定：Grand Theft Auto VI"}},
        {"These messages appear when someone hovers over each image in Discord. Leave either field empty to use the default game title.",{"These messages appear when someone hovers over each image in Discord. Leave either field empty to use the default game title.","Ces textes s’affichent au survol de chaque image dans Discord. Laissez un champ vide pour utiliser le titre du jeu par défaut.","Estos textos aparecen al pasar el cursor sobre cada imagen en Discord. Deja un campo vacío para usar el título predeterminado del juego.","Diese Texte erscheinen beim Überfahren der Bilder in Discord. Leer lassen, um den Standard-Spieltitel zu verwenden.","Эти сообщения отображаются при наведении на изображения в Discord. Оставьте поле пустым, чтобы использовать название игры по умолчанию.","鼠标悬停在 Discord 图片上时会显示这些文字。留空则使用默认游戏名称。","Discordで画像にカーソルを合わせると表示されます。空欄の場合は既定のゲーム名を使用します。"}},
        {"Changes are applied to the live Discord activity while the game is detected.",{"Changes are applied to the live Discord activity while the game is detected.","Les modifications sont appliquées à l’activité Discord lorsque le jeu est détecté.","Los cambios se aplican a la actividad de Discord cuando se detecta el juego.","Änderungen werden bei erkanntem Spiel auf die aktive Discord-Aktivität angewendet.","Изменения применяются к активности Discord, когда игра обнаружена.","检测到游戏时，更改会应用到实时 Discord 活动。","ゲーム検出中に変更がDiscordアクティビティへ反映されます。"}},
        {"PROFILES",{"PROFILES","PROFILS","PERFILES","PROFILE","ПРОФИЛИ","配置文件","プロファイル"}},
        {"Profiles are saved locally and remain available after restarting the app.",{"Profiles are saved locally and remain available after restarting the app.","Les profils sont enregistrés localement et restent disponibles après le redémarrage de l’application.","Los perfiles se guardan localmente y siguen disponibles después de reiniciar la aplicación.","Profile werden lokal gespeichert und sind nach einem Neustart weiterhin verfügbar.","Профили сохраняются локально и остаются доступными после перезапуска приложения.","配置文件保存在本地，重启应用后仍可使用。","プロファイルはローカルに保存され、アプリの再起動後も利用できます。"}},
        {"LIVE PREVIEW",{"LIVE PREVIEW","APERÇU EN DIRECT","VISTA PREVIA EN DIRECTO","LIVE-VORSCHAU","ПРЕДПРОСМОТР В РЕАЛЬНОМ ВРЕМЕНИ","实时预览","ライブプレビュー"}},
        {"Details and State cannot be empty.",{"Details and State cannot be empty.","Les champs Détails et État ne peuvent pas être vides.","Los campos Detalles y Estado no pueden estar vacíos.","Details und Status dürfen nicht leer sein.","Поля подробностей и состояния не могут быть пустыми.","详情和状态不能为空。","詳細とステータスは空欄にできません。"}},
        {"Each field must be 128 characters or fewer.",{"Each field must be 128 characters or fewer.","Chaque champ doit contenir au maximum 128 caractères.","Cada campo debe tener 128 caracteres o menos.","Jedes Feld darf höchstens 128 Zeichen enthalten.","Каждое поле должно содержать не более 128 символов.","每个字段不得超过 128 个字符。","各フィールドは128文字以内にしてください。"}},
        {"Applied! Discord will refresh on the next presence update.",{"Applied! Discord will refresh on the next presence update.","Appliqué ! Discord actualisera l’activité lors de la prochaine mise à jour de présence.","¡Aplicado! Discord actualizará la actividad en la próxima actualización de presencia.","Übernommen! Discord aktualisiert die Aktivität bei der nächsten Präsenzaktualisierung.","Применено! Discord обновит активность при следующем обновлении статуса.","已应用！Discord 将在下一次状态更新时刷新。","適用しました。次回のプレゼンス更新時にDiscordへ反映されます。"}},
        {"Custom Presence customisation is enabled.",{"Custom Presence customisation is enabled.","La personnalisation de Custom Presence est activée.","La personalización de Custom Presence está activada.","Die Anpassung von Custom Presence ist aktiviert.","Настройка Custom Presence включена.","Custom Presence 自定义功能已启用。","Custom Presenceのカスタマイズが有効です。"}},
        {"Original default Discord activity restored.",{"Original default Discord activity restored.","L’activité Discord par défaut a été restaurée.","Se ha restaurado la actividad predeterminada de Discord.","Die ursprüngliche Discord-Standardaktivität wurde wiederhergestellt.","Стандартная активность Discord восстановлена.","已恢复 Discord 原始默认活动。","Discordの既定アクティビティを復元しました。"}},
        {"Delete this saved profile?",{"Delete this saved profile?","Supprimer ce profil enregistré ?","¿Eliminar este perfil guardado?","Dieses gespeicherte Profil löschen?","Удалить этот сохранённый профиль?","删除此保存的配置文件？","この保存済みプロファイルを削除しますか？"}},
        {"Version ",{"Version ","Version ","Versión ","Version ","Версия ","版本 ","バージョン "}},
        {" is available. Download and install it now?",{" is available. Download and install it now?"," est disponible. La télécharger et l’installer maintenant ?"," está disponible. ¿Descargarla e instalarla ahora?"," ist verfügbar. Jetzt herunterladen und installieren?"," доступна. Скачать и установить сейчас?"," 已推出。现在下载并安装？"," が利用可能です。今すぐダウンロードしてインストールしますか？"}},
        {"The backend file gta-rp-backend.exe is missing.",{"The backend file gta-rp-backend.exe is missing.","Le fichier backend gta-rp-backend.exe est introuvable.","No se encuentra el archivo de backend gta-rp-backend.exe.","Die Backend-Datei gta-rp-backend.exe fehlt.","Файл серверной части gta-rp-backend.exe не найден.","缺少后端文件 gta-rp-backend.exe。","バックエンドファイル gta-rp-backend.exe が見つかりません。"}},
        {"The background service could not be started.",{"The background service could not be started.","Impossible de démarrer le service en arrière-plan.","No se pudo iniciar el servicio en segundo plano.","Der Hintergrunddienst konnte nicht gestartet werden.","Не удалось запустить фоновую службу.","无法启动后台服务。","バックグラウンドサービスを起動できませんでした。"}},
        {"Connected",{"Connected","Connecté","Conectado","Verbunden","Подключено","已连接","接続済み"}},
        {"Reset custom presence to the application defaults?",{"Reset custom presence to the application defaults?","Rétablir les paramètres par défaut de Custom Presence ?","¿Restablecer Custom Presence a los valores predeterminados de la aplicación?","Custom Presence auf die App-Standardwerte zurücksetzen?","Сбросить Custom Presence к настройкам приложения по умолчанию?","将 Custom Presence 重置为应用默认设置？","Custom Presenceをアプリの既定値にリセットしますか？"}},
        {"SETTINGS",{"SETTINGS","PARAMÈTRES","AJUSTES","EINSTELLUNGEN","НАСТРОЙКИ","设置","設定"}},
        {"Map",{"Map","Carte","Mapa","Karte","Карта","地图","マップ"}},
        {"Startup setting",{"Startup setting","Paramètre de démarrage","Configuración de inicio","Starteinstellung","Параметр запуска","启动设置","起動設定"}},
        {"Stable",{"Stable","Stable","Estable","Stable","Стабильная","稳定版","Stable"}},
        {"Beta",{"Beta","Bêta","Beta","Beta","Бета","测试版","ベータ"}},
        {"GTA RichP",{"GTA RichP","GTA RichP","GTA RichP","GTA RichP","GTA RichP","GTA RichP","GTA RichP"}},
        {"RELEASE NOTES  /  CHANGE HISTORY",{"RELEASE NOTES  /  CHANGE HISTORY","NOTES DE VERSION  /  HISTORIQUE","NOTAS DE LA VERSIÓN  /  HISTORIAL","VERSIONSHINWEISE  /  ÄNDERUNGSHISTORIE","ПРИМЕЧАНИЯ К ВЫПУСКУ  /  ИСТОРИЯ ИЗМЕНЕНИЙ","发行说明  /  更新历史","リリースノート  /  変更履歴"}},
        {"WORKSPACE",{"WORKSPACE","ESPACE DE TRAVAIL","ESPACIO DE TRABAJO","ARBEITSBEREICH","РАБОЧАЯ ОБЛАСТЬ","工作区","ワークスペース"}},
        {"UPDATER",{"UPDATER","MISE À JOUR","ACTUALIZADOR","UPDATER","ОБНОВЛЕНИЕ","更新程序","アップデーター"}},
        {"Game telemetry connected",{"Game telemetry connected","Télémétrie du jeu connectée","Telemetría del juego conectada","Spieltelemetrie verbunden","Телеметрия игры подключена","游戏遥测已连接","ゲームテレメトリーに接続しました"}},
        {"Automatic activity is disabled",{"Automatic activity is disabled","L’activité automatique est désactivée","La actividad automática está desactivada","Automatische Aktivität ist deaktiviert","Автоматическая активность отключена","自动活动已禁用","自動アクティビティは無効です"}},
        {"Waiting for GTA RichP’s in-process telemetry bridge",{"Waiting for GTA RichP’s in-process telemetry bridge","En attente du pont de télémétrie intégré à GTA RichP","Esperando el puente de telemetría integrado de GTA RichP","Warte auf die integrierte Telemetriebrücke von GTA RichP","Ожидание встроенного моста телеметрии GTA RichP","正在等待 GTA RichP 进程内遥测桥接","GTA RichPのプロセス内テレメトリーブリッジを待機中"}},
        {"Automatic activity is enabled; waiting for GTA VI",{"Automatic activity is enabled; waiting for GTA VI","L’activité automatique est activée ; en attente de GTA VI","La actividad automática está activada; esperando a GTA VI","Automatische Aktivität aktiviert; warte auf GTA VI","Автоматическая активность включена; ожидание GTA VI","自动活动已启用；正在等待 GTA VI","自動アクティビティが有効です。GTA VIを待機中"}},
        {"Waiting for GTA VI to start inside Tequila",{"Waiting for GTA VI to start inside Tequila","En attente du démarrage de GTA VI dans Tequila","Esperando a que GTA VI se inicie dentro de Tequila","Warte darauf, dass GTA VI in Tequila gestartet wird","Ожидание запуска GTA VI в Tequila","正在等待 GTA VI 在 Tequila 中启动","Tequila内でGTA VIが起動するのを待機中"}},
        {"GTA VI detected, but its executable image does not match the supported build",{"GTA VI detected, but its executable image does not match the supported build","GTA VI détecté, mais son image exécutable ne correspond pas à la version prise en charge.","Se ha detectado GTA VI, pero su imagen ejecutable no coincide con la versión compatible.","GTA VI erkannt, aber das ausführbare Abbild entspricht nicht der unterstützten Version.","GTA VI обнаружена, но исполняемый образ не соответствует поддерживаемой сборке.","已检测到 GTA VI，但其可执行映像与受支持版本不匹配","GTA VIを検出しましたが、実行イメージが対応ビルドと一致しません"}},

        {"Telemetry listener unavailable",{"Telemetry listener unavailable","Le récepteur de télémétrie est indisponible","El receptor de telemetría no está disponible","Der Telemetrieempfänger ist nicht verfügbar","Приёмник телеметрии недоступен","遥测接收器不可用","テレメトリー受信機を利用できません"}},
        {"GTA VI detected; build identity is not yet available",{"GTA VI detected; build identity is not yet available","GTA VI détecté ; identité de la version pas encore disponible","GTA VI detectado; la identidad de la versión aún no está disponible","GTA VI erkannt; Build-Identität noch nicht verfügbar","GTA VI обнаружена; идентификатор сборки пока недоступен","已检测到 GTA VI；尚无法识别构建版本","GTA VIを検出しました。ビルド識別情報はまだ利用できません"}},
        {"Presence paused",{"Presence paused","Présence en pause","Presencia en pausa","Präsenz pausiert","Присутствие приостановлено","状态显示已暂停","プレゼンスを一時停止中"}},
        {"Discord Rich Presence is live",{"Discord Rich Presence is live","Discord Rich Presence est actif","Discord Rich Presence está activo","Discord Rich Presence ist aktiv","Discord Rich Presence активен","Discord Rich Presence 正在显示","Discord Rich Presenceは有効です"}},
        {"Waiting for Discord desktop",{"Waiting for Discord desktop","En attente de l’application Discord","Esperando a la aplicación de Discord","Warte auf die Discord-Desktop-App","Ожидание приложения Discord","正在等待 Discord 桌面应用","Discordデスクトップアプリを待機中"}},
        {"Waiting for GTA VI",{"Waiting for GTA VI","En attente de GTA VI","Esperando a GTA VI","Warte auf GTA VI","Ожидание GTA VI","正在等待 GTA VI","GTA VIを待機中"}},
    };

    const int index = qBound(0, language, 6);
    return words.contains(source) ? words.value(source).value(index, source) : source;
}
QString translatedNote(int language, const QString &source) {
    static const QHash<QString, QStringList> notes = {
        {"v0.6.0-beta.1 · Seven-language localisation refresh",{"v0.6.0-beta.1 · Seven-language localisation refresh","v0.6.0-beta.1 · Actualisation des traductions en sept langues","v0.6.0-beta.1 · Actualización de la localización en siete idiomas","v0.6.0-beta.1 · Aktualisierung der Übersetzungen in sieben Sprachen","v0.6.0-beta.1 · Обновление переводов на семь языков","v0.6.0-beta.1 · 七种语言本地化更新","v0.6.0-beta.1 · 7言語のローカライズを更新"}},
        {"Refreshed translations across the main application workspaces and controls in English, French, Spanish, German, Russian, Chinese and Japanese. Updated Live Activity, Custom Presence, Settings, navigation, status labels and common actions so language selection is applied consistently across the Beta interface. Existing telemetry scope and Custom Presence priority are unchanged.",{"Refreshed translations across the main application workspaces and controls in English, French, Spanish, German, Russian, Chinese and Japanese. Updated Live Activity, Custom Presence, Settings, navigation, status labels and common actions so language selection is applied consistently across the Beta interface. Existing telemetry scope and Custom Presence priority are unchanged.","Actualisation des traductions des principaux espaces de travail et commandes de l’application en anglais, français, espagnol, allemand, russe, chinois et japonais. Live Activity, Custom Presence, les paramètres, la navigation, les statuts et les actions courantes ont été mis à jour afin que le choix de langue soit appliqué de manière plus cohérente dans l’interface Beta. La portée de la télémétrie et la priorité de Custom Presence restent inchangées.","Se actualizaron las traducciones de las principales áreas y controles de la aplicación en inglés, francés, español, alemán, ruso, chino y japonés. Se revisaron Live Activity, Custom Presence, los ajustes, la navegación, los estados y las acciones habituales para aplicar el idioma de forma más coherente en la interfaz Beta. El alcance de la telemetría y la prioridad de Custom Presence no cambian.","Die Übersetzungen der wichtigsten Arbeitsbereiche und Steuerelemente wurden auf Englisch, Französisch, Spanisch, Deutsch, Russisch, Chinesisch und Japanisch aktualisiert. Live Activity, Custom Presence, Einstellungen, Navigation, Statusanzeigen und häufige Aktionen wurden überarbeitet, damit die Sprachauswahl in der Beta-Oberfläche einheitlicher angewendet wird. Umfang der Telemetrie und Vorrang von Custom Presence bleiben unverändert.","Обновлены переводы основных разделов и элементов управления приложения на английский, французский, испанский, немецкий, русский, китайский и японский языки. Переработаны Live Activity, Custom Presence, настройки, навигация, индикаторы состояния и основные действия, чтобы выбранный язык применялся в интерфейсе Beta более последовательно. Объём телеметрии и приоритет Custom Presence не изменились.","更新了应用主要工作区和控件的七种语言翻译：英语、法语、西班牙语、德语、俄语、中文和日语。改进了 Live Activity、Custom Presence、设置、导航、状态标签和常用操作的翻译，使 Beta 界面更一致地应用所选语言。遥测范围和 Custom Presence 的优先级保持不变。","英語、フランス語、スペイン語、ドイツ語、ロシア語、中国語、日本語について、アプリの主要なワークスペースと操作項目の翻訳を更新しました。Live Activity、Custom Presence、設定、ナビゲーション、ステータス表示、一般的な操作を見直し、Betaインターフェース全体で選択した言語がより一貫して反映されるようにしました。テレメトリーの範囲とCustom Presenceの優先順位に変更はありません。"}},
        {"v0.5.3 HF1  ·  Updater, detection and compatibility baseline", {"v0.5.3 HF1  ·  Updater, detection and compatibility baseline", "v0.5.3 HF1  ·  Fiabilité du programme de mise à jour, détection et compatibilité", "v0.5.3 HF1  ·  Fiabilidad del actualizador, detección y compatibilidad", "v0.5.3 HF1  ·  Updater, Erkennung und Kompatibilitätsbasis", "v0.5.3 HF1  ·  Надёжность обновления, обнаружение и совместимость", "v0.5.3 HF1  ·  更新程序、检测与兼容性基线", "v0.5.3 HF1  ·  アップデーター、検出、互換性の基準"}},
        {"HF1 improves GTA VI detection and updater reliability. Important: install v0.5.3 HF1 manually by exiting GTA RichP completely (including from the system tray), downloading the portable ZIP from the GitHub release, and extracting it over the existing installation. Keep your existing `config` folder and settings. The in-app update from older versions may fail, so do not rely on it for this one-time upgrade. HF1 includes an updater compatibility change intended to support future in-app updates, but this cannot be fully verified until the next Stable release, v0.5.4, is available and the HF1-to-v0.5.4 update has been tested. Until then, future in-app update compatibility remains unverified. v0.5.3 HF1 is the minimum supported Stable version. Older Stable and Beta releases are no longer offered in the in-app version selector; older GitHub releases remain available for historical reference.", {"HF1 improves GTA VI detection and updater reliability. Important: install v0.5.3 HF1 manually by downloading the portable ZIP from the GitHub release and extracting it over the existing installation. The in-app update from older versions may fail, so do not rely on it for this one-time upgrade. HF1 includes an updater compatibility change intended to support future in-app updates, but this cannot be fully verified until the next Stable release, v0.5.4, is available and the HF1-to-v0.5.4 update has been tested. Until then, future in-app update compatibility remains unverified. v0.5.3 HF1 is the minimum supported Stable version. Older Stable and Beta releases are no longer offered in the in-app version selector; older GitHub releases remain available for historical reference.", "HF1 améliore la détection de GTA VI et la fiabilité du programme de mise à jour. Important : installez manuellement v0.5.3 HF1 en quittant complètement GTA RichP (y compris depuis la zone de notification), puis en téléchargeant le ZIP portable depuis la version GitHub et en l’extrayant sur l’installation existante. Conservez votre dossier `config` et vos paramètres. La mise à jour intégrée depuis les anciennes versions peut échouer ; ne l’utilisez donc pas pour cette mise à niveau unique. HF1 inclut une modification destinée à assurer la compatibilité des futures mises à jour intégrées, mais celle-ci ne pourra être entièrement vérifiée qu’à la sortie de la prochaine version Stable, v0.5.4, après un test de la mise à jour de HF1 vers v0.5.4. D’ici là, cette compatibilité reste non vérifiée. v0.5.3 HF1 devient la version Stable minimale prise en charge. Les anciennes versions Stable et Beta ne sont plus proposées dans le sélecteur intégré ; les anciennes versions GitHub restent disponibles à titre d’historique.", "HF1 mejora la detección de GTA VI y la fiabilidad del actualizador. Importante: instala v0.5.3 HF1 manualmente cerrando GTA RichP por completo (también desde la bandeja del sistema), descargando el ZIP portátil desde la versión de GitHub y extrayéndolo sobre la instalación existente. Conserva tu carpeta `config` y tus ajustes. La actualización integrada desde versiones anteriores puede fallar, así que no dependas de ella para esta actualización puntual. HF1 incluye un cambio de compatibilidad del actualizador destinado a permitir futuras actualizaciones desde la aplicación, pero no podrá verificarse por completo hasta que esté disponible la próxima versión Stable, v0.5.4, y se pruebe la actualización de HF1 a v0.5.4. Hasta entonces, la compatibilidad de futuras actualizaciones seguirá sin verificarse. v0.5.3 HF1 será la versión Stable mínima admitida. Las versiones Stable y Beta antiguas dejarán de aparecer en el selector de versiones de la aplicación; las versiones antiguas de GitHub seguirán disponibles como referencia histórica.", "HF1 verbessert die GTA-VI-Erkennung und die Zuverlässigkeit des Updaters. Wichtig: Installiere v0.5.3 HF1 manuell, indem du GTA RichP vollständig beendest (auch über das Infobereichssymbol), die portable ZIP-Datei aus dem GitHub-Release herunterlädst und über die bestehende Installation entpackst. Behalte deinen vorhandenen `config`-Ordner und deine Einstellungen bei. Das In-App-Update von älteren Versionen kann fehlschlagen; verlasse dich für dieses einmalige Upgrade daher nicht darauf. HF1 enthält eine Änderung, die zukünftige In-App-Updates ermöglichen soll. Vollständig überprüfen lässt sich dies jedoch erst, wenn die nächste Stable-Version v0.5.4 verfügbar ist und das Update von HF1 auf v0.5.4 getestet wurde. Bis dahin ist die Kompatibilität zukünftiger Updates nicht bestätigt. v0.5.3 HF1 wird die älteste unterstützte Stable-Version. Ältere Stable- und Beta-Versionen werden nicht mehr im In-App-Versionsauswahlmenü angeboten; ältere GitHub-Releases bleiben als Archiv verfügbar.", "HF1 повышает надёжность обнаружения GTA VI и работы программы обновления. Важно: установите v0.5.3 HF1 вручную — полностью закройте GTA RichP (в том числе через значок в системном трее), скачайте портативный ZIP-архив из релиза GitHub и распакуйте его поверх существующей установки. Сохраните существующую папку `config` и настройки. Встроенное обновление со старых версий может не сработать, поэтому для этого разового перехода не следует на него полагаться. HF1 содержит изменение, призванное обеспечить совместимость будущих обновлений из приложения, однако полностью проверить его можно будет только после выхода следующей Stable-версии v0.5.4 и тестирования обновления с HF1 до v0.5.4. До этого совместимость будущих обновлений остаётся неподтверждённой. v0.5.3 HF1 станет минимальной поддерживаемой Stable-версией. Старые версии Stable и Beta больше не будут отображаться в списке версий приложения; старые релизы GitHub останутся доступны для истории.", "HF1 改进了 GTA VI 检测和更新程序的可靠性。重要提示：请手动安装 v0.5.3 HF1，先完全退出 GTA RichP（包括系统托盘），再从 GitHub Release 下载便携 ZIP 并解压覆盖现有安装。请保留现有的 `config` 文件夹和设置。旧版本的应用内更新可能失败，因此这次升级请不要依赖应用内更新。HF1 包含一项旨在支持未来应用内更新的兼容性改动，但只有在下一版 Stable v0.5.4 发布并完成从 HF1 升级到 v0.5.4 的测试后，才能全面验证。在此之前，未来应用内更新的兼容性尚未得到确认。v0.5.3 HF1 将成为最低受支持的 Stable 版本。应用内版本选择器将不再显示旧版 Stable 和 Beta；旧版 GitHub Release 仍会保留作历史参考。", "HF1ではGTA VIの検出とアップデーターの信頼性を改善しました。重要：GTA RichPを（システムトレイからも）完全に終了してから、GitHubリリースからポータブルZIPをダウンロードし、既存のインストール先に展開してv0.5.3 HF1を手動でインストールしてください。旧バージョンからのアプリ内更新は失敗する可能性があるため、この一度限りの更新では利用しないでください。HF1には今後のアプリ内更新を可能にすることを目的とした互換性変更が含まれていますが、次のStable版v0.5.4が公開され、HF1からv0.5.4への更新をテストするまでは完全に検証できません。それまでは今後の更新互換性は未確認です。v0.5.3 HF1が最低サポートStable版になります。古いStableおよびBeta版はアプリ内のバージョン選択欄に表示されなくなりますが、過去のGitHubリリースは履歴として残ります。"}},
        {"v0.5.3  ·  Modern dropdowns and clearer controls", {"v0.5.3  ·  Modern dropdowns and clearer controls", "v0.5.3  ·  Modern dropdowns and clearer controls", "v0.5.3  ·  Menus déroulants modernisés et commandes plus claires", "v0.5.3  ·  Menús desplegables modernos y controles más claros", "v0.5.3  ·  Moderne Dropdowns und klarere Bedienelemente", "v0.5.3  ·  Современные раскрывающиеся списки и понятные элементы управления", "v0.5.3  ·  现代化下拉菜单与更清晰的控件", "v0.5.3  ·  モダンなドロップダウンと分かりやすい操作"}},
        {"Dropdown menus across the application have been refreshed with a consistent modern appearance, improved spacing, borders, hover and selected states. A visible down arrow now makes it clear that each selector can be opened. The update covers language, update channel, version history, profiles and Discord image asset selectors. Existing selection behaviour, translations and Stable/Beta channel handling are preserved. The in-app Patch Notes have also been reformatted with clearer summaries, section headings and bullet points for easier reading, while keeping the existing expandable release entries and text sizing.", {"Dropdown menus across the application have been refreshed with a consistent modern appearance, improved spacing, borders, hover and selected states. A visible down arrow now makes it clear that each selector can be opened. The update covers language, update channel, version history, profiles and Discord image asset selectors. Existing selection behaviour, translations and Stable/Beta channel handling are preserved.", "Dropdown menus across the application have been refreshed with a consistent modern appearance, improved spacing, borders, hover and selected states. A visible down arrow now makes it clear that each selector can be opened. The update covers language, update channel, version history, profiles and Discord image asset selectors. Existing selection behaviour, translations and Stable/Beta channel handling are preserved.", "Les menus déroulants de l’application ont été modernisés avec une apparence cohérente, un espacement amélioré et des états de survol et de sélection plus clairs. Une flèche vers le bas indique désormais visiblement que chaque sélecteur peut être ouvert. La mise à jour concerne la langue, le canal de mise à jour, l’historique des versions, les profils et les ressources d’images Discord. Le comportement existant, les traductions et la gestion des canaux Stable/Beta sont préservés. Les notes de version intégrées à l’application ont également été réorganisées avec des résumés, des sous-titres et des listes à puces plus lisibles, sans modifier leur taille de texte ni leur fonctionnement dépliable.", "Los menús desplegables de toda la aplicación se han actualizado con un aspecto moderno y coherente, mejor espaciado y estados de selección y al pasar el cursor más claros. Ahora se muestra una flecha hacia abajo para indicar que cada selector se puede abrir. La actualización incluye el idioma, el canal de actualización, el historial de versiones, los perfiles y los recursos de imágenes de Discord. Se mantienen el comportamiento, las traducciones y la gestión de los canales Stable/Beta. Las notas de versión de la aplicación también se han reorganizado con resúmenes, subtítulos y listas más fáciles de leer, sin cambiar el tamaño del texto ni el formato desplegable.", "Die Dropdown-Menüs der gesamten Anwendung wurden mit einem einheitlichen, modernen Erscheinungsbild, verbesserten Abständen sowie klareren Hover- und Auswahlzuständen überarbeitet. Ein sichtbarer Pfeil nach unten zeigt nun, dass sich jeder Auswahlbereich öffnen lässt. Die Änderung umfasst Sprache, Update-Kanal, Versionsverlauf, Profile und Discord-Bildressourcen. Bestehendes Auswahlverhalten, Übersetzungen und die Stable-/Beta-Kanalverwaltung bleiben erhalten. Die In-App-Versionshinweise wurden außerdem mit klareren Zusammenfassungen, Zwischenüberschriften und Aufzählungen lesbarer gestaltet, ohne Schriftgröße oder aufklappbares Verhalten zu ändern.", "Выпадающие списки во всём приложении получили единый современный вид, улучшенные отступы и более понятные состояния при наведении и выборе. Теперь видимая стрелка вниз показывает, что список можно раскрыть. Изменения охватывают выбор языка, канал обновлений, историю версий, профили и ресурсы изображений Discord. Прежнее поведение, переводы и разделение каналов Stable/Beta сохранены. Примечания о версиях в приложении также получили более понятную структуру с краткими итогами, подзаголовками и списками, при этом размер текста и раскрытие записей не изменились.", "应用中的下拉菜单统一采用了现代化外观，优化了间距、边框、悬停和选中状态。现在增加了清晰可见的向下箭头，提示用户可以展开选择。此次更新涵盖语言、更新通道、版本历史、配置文件和 Discord 图片资源选择器。原有选择行为、翻译以及 Stable/Beta 通道处理均保持不变。应用内更新说明也重新整理为更清晰的摘要、小标题和项目列表，同时保留原有字号和折叠展开方式。", "アプリ全体のドロップダウンメニューを統一感のあるモダンなデザインに刷新し、余白、境界線、ホバー状態、選択状態を改善しました。各セレクターを開けることが分かるよう、下向き矢印も表示します。言語、更新チャンネル、バージョン履歴、プロファイル、Discord画像アセットの選択欄が対象です。既存の選択動作、翻訳、Stable/Betaチャンネルの処理は維持されます。アプリ内の更新履歴も、要約・小見出し・箇条書きを使って読みやすく整理しました。文字サイズと折りたたみ式の表示方法は変更していません。"}},
        {"v0.5.2  ·  Custom Presence workspace redesign", {"v0.5.2  ·  Custom Presence workspace redesign", "v0.5.2  ·  Refonte de l’espace de présence personnalisée", "v0.5.2  ·  Rediseño del espacio de presencia personalizada", "v0.5.2  ·  Neugestaltung des Custom-Presence-Arbeitsbereichs", "v0.5.2  ·  Обновление интерфейса пользовательского статуса", "v0.5.2  ·  自定义状态工作区重新设计", "v0.5.2  ·  カスタムプレゼンス画面の再設計"}},
        {"The Custom Presence workspace has been redesigned for a clearer workflow. Live Preview now appears at the top, followed by separate Text Content and Image Customisation sections, with Profiles kept in their own section. The preview now loads and displays the actual Discord application images instead of only showing asset keys, including refreshed asset selections. Preview text has cleaner spacing and no distracting outlines. The layout and labels are available in all seven supported languages.", {"The Custom Presence workspace has been redesigned for a clearer workflow. Live Preview now appears at the top, followed by separate Text Content and Image Customisation sections, with Profiles kept in their own section. The preview now loads and displays the actual Discord application images instead of only showing asset keys, including refreshed asset selections. Preview text has cleaner spacing and no distracting outlines. The layout and labels are available in all seven supported languages.", "L’espace de présence personnalisée a été repensé pour offrir un flux de travail plus clair. L’aperçu en direct apparaît désormais en haut, suivi de sections distinctes pour le contenu textuel et la personnalisation des images ; les profils disposent de leur propre section. L’aperçu charge et affiche désormais les véritables images de l’application Discord au lieu de montrer uniquement les clés des ressources, y compris après l’actualisation des ressources. Le texte de l’aperçu bénéficie d’un espacement plus net et n’a plus de contours gênants. La mise en page et les libellés sont disponibles dans les sept langues prises en charge.", "Se ha rediseñado el espacio de Presencia personalizada para ofrecer un flujo de trabajo más claro. La vista previa en directo aparece ahora en la parte superior, seguida de secciones separadas para el contenido de texto y la personalización de imágenes; los perfiles tienen su propia sección. La vista previa ahora carga y muestra las imágenes reales de la aplicación de Discord en lugar de limitarse a mostrar las claves de los recursos, incluso después de actualizar los recursos. El texto de la vista previa tiene un espaciado más limpio y ya no muestra contornos molestos. El diseño y las etiquetas están disponibles en los siete idiomas compatibles.", "Der Arbeitsbereich für Custom Presence wurde für einen übersichtlicheren Ablauf neu gestaltet. Die Live-Vorschau befindet sich jetzt ganz oben, gefolgt von getrennten Bereichen für Textinhalt und Bildanpassung; Profile haben einen eigenen Bereich. Die Vorschau lädt und zeigt nun die tatsächlichen Bilder der Discord-Anwendung statt nur der Asset-Schlüssel, auch nach dem Aktualisieren der Assets. Der Vorschautext ist klarer angeordnet und störende Umrandungen wurden entfernt. Layout und Beschriftungen sind in allen sieben unterstützten Sprachen verfügbar.", "Рабочая область пользовательского статуса переработана для более удобной работы. Предпросмотр теперь расположен вверху, за ним следуют отдельные разделы для текста и настройки изображений; профили вынесены в собственный раздел. Предпросмотр загружает и показывает реальные изображения приложения Discord, а не только ключи ресурсов, в том числе после обновления списка ресурсов. Текст в предпросмотре расположен аккуратнее, отвлекающие рамки убраны. Интерфейс и подписи доступны на всех семи поддерживаемых языках.", "自定义状态工作区经过重新设计，操作流程更加清晰。实时预览现在位于顶部，下方分别是文本内容和图片自定义区域，配置文件也保留在独立区域中。预览现在会加载并显示 Discord 应用中的实际图片，而不只是显示资源键；刷新资源后也会更新。预览文字的间距更加整洁，并移除了干扰视觉的边框。布局和标签支持全部七种语言。", "カスタムプレゼンス画面を、より分かりやすい操作フローになるよう再設計しました。ライブプレビューを最上部に配置し、その下にテキスト内容と画像カスタマイズの各セクションを分け、プロファイルも独立したセクションに整理しました。プレビューにはアセットキーだけでなくDiscordアプリの実際の画像が読み込まれて表示され、アセット更新後も反映されます。プレビュー文字の間隔を整え、不要な枠線を取り除きました。レイアウトとラベルは7つの対応言語で利用できます。"}},
        {"v0.5.1  ·  Live logs and session cleanup", {"v0.5.1  ·  Live logs and session cleanup", "v0.5.1  ·  Journaux en direct et nettoyage des sessions", "v0.5.1  ·  Registros en directo y limpieza de sesiones", "v0.5.1  ·  Live-Protokolle und Sitzungsbereinigung", "v0.5.1  ·  Живые журналы и очистка сеансов", "v0.5.1  ·  实时日志与会话清理", "v0.5.1  ·  ライブログとセッションのクリーンアップ"}},
        {"Fixed log session handling so each backend launch starts with a fresh log file. The Logs page now refreshes automatically while open, without a manual refresh button, and preserves your scroll position unless you are already at the bottom.", {"Fixed log session handling so each backend launch starts with a fresh log file. The Logs page now refreshes automatically while open, without a manual refresh button, and preserves your scroll position unless you are already at the bottom.", "Correction de la gestion des sessions de journalisation : chaque démarrage du service crée un nouveau fichier de journal. La page Journaux s’actualise automatiquement lorsqu’elle est ouverte, sans bouton d’actualisation, et conserve la position de défilement sauf si vous êtes déjà en bas.", "Se corrigió la gestión de las sesiones de registro: cada inicio del servicio crea un archivo de registro nuevo. La página Registros se actualiza automáticamente mientras está abierta, sin botón de actualización, y conserva la posición de desplazamiento salvo que ya estés al final.", "Die Protokoll-Sitzungsverwaltung wurde korrigiert: Bei jedem Start des Hintergrunddienstes wird eine neue Protokolldatei angelegt. Die Protokollseite aktualisiert sich automatisch, solange sie geöffnet ist, ohne manuelle Aktualisierung, und behält die Scrollposition bei, sofern man sich nicht bereits am Ende befindet.", "Исправлена обработка сеансов журналирования: при каждом запуске фоновой службы создаётся новый файл журнала. Страница журналов обновляется автоматически, пока открыта, без кнопки обновления, и сохраняет положение прокрутки, если пользователь ещё не находится внизу.", "修复了日志会话处理：每次启动后台服务都会创建新的日志文件。日志页面打开时会自动刷新，无需手动点击刷新按钮；除非当前已滚动到底部，否则会保留滚动位置。", "ログセッションの処理を修正し、バックエンドを起動するたびに新しいログファイルを作成します。ログページを開いている間は手動更新ボタンなしで自動更新され、すでに最下部にいる場合を除いてスクロール位置を維持します。"}},
        {"v0.5.0  ·  Custom Rich Presence and application reliability", {"v0.5.0  ·  Custom Rich Presence and application reliability", "v0.5.0  ·  Présence personnalisée et fiabilité de l’application", "v0.5.0  ·  Presencia personalizada y fiabilidad de la aplicación", "v0.5.0  ·  Benutzerdefinierte Präsenz und Zuverlässigkeit", "v0.5.0  ·  Настраиваемый статус и надёжность приложения", "v0.5.0  ·  自定义 Rich Presence 与应用可靠性", "v0.5.0  ·  カスタムRich Presenceとアプリの信頼性"}},
        {"Across the v0.5.0 Beta development cycle, the application grew from the Custom Presence interface foundations into a complete editor. Details and State can be customised and applied to Discord live; values persist across restarts and can be saved in named profiles. Users can create, load, overwrite and delete profiles. Main and optional small Discord images can be selected from uploaded application assets or entered manually, with custom hover text and a live preview that renders the actual images. Image settings are saved with profiles and changes apply without restarting. The release also adds seven-language localisation across the Custom Presence experience, consolidated Patch Notes, a dedicated Logs page with backend diagnostics, faster startup and release checks, and interface refinements. Reliability work includes safer settings/profile handling, input validation and reset-to-defaults, prompt pause/resume with Discord activity cleared while paused, preserved default presence and timestamps, improved Stable/Beta channel handling, newest-first semantic version ordering, supported-release filtering, verified downloads with SHA-256, settings preservation and safer updater installation/rollback. Beta builds also integrated tested Stable maintenance fixes and regression coverage. RC.2 adds a master switch for Custom Presence: disabling customisation restores the original default Discord activity while retaining saved custom values. Restore Defaults also repairs the canonical main image. Final tests cover main-only, no-image and dual-image configurations. The Windows application is now named GTA-RichP.exe, with automatic migration from the previous executable name.", {"Across the v0.5.0 Beta development cycle, the application grew from the Custom Presence interface foundations into a complete editor. Details and State can be customised and applied to Discord live; values persist across restarts and can be saved in named profiles. Users can create, load, overwrite and delete profiles. Main and optional small Discord images can be selected from uploaded application assets or entered manually, with custom hover text and a live preview that renders the actual images. Image settings are saved with profiles and changes apply without restarting. The release also adds seven-language localisation across the Custom Presence experience, consolidated Patch Notes, a dedicated Logs page with backend diagnostics, faster startup and release checks, and interface refinements. Reliability work includes safer settings/profile handling, input validation and reset-to-defaults, prompt pause/resume with Discord activity cleared while paused, preserved default presence and timestamps, improved Stable/Beta channel handling, newest-first semantic version ordering, supported-release filtering, verified downloads with SHA-256, settings preservation and safer updater installation/rollback. Beta builds also integrated tested Stable maintenance fixes and regression coverage. RC.2 adds a master switch for Custom Presence: disabling customisation restores the original default Discord activity while retaining saved custom values. Restore Defaults also repairs the canonical main image. Final tests cover main-only, no-image and dual-image configurations. The Windows application is now named GTA-RichP.exe, with automatic migration from the previous executable name.", "Le cycle Beta de v0.5.0 transforme les bases de la présence personnalisée en éditeur complet : détails et état modifiables et appliqués en direct à Discord, paramètres persistants et profils nommés pouvant être créés, chargés, remplacés et supprimés. Choix d’une image principale et d’une petite image facultative parmi les ressources Discord ou saisie manuelle, textes au survol personnalisés et aperçu des images réelles. Ajout de la localisation en sept langues, de notes de version regroupées, d’une page Journaux avec diagnostics, d’un démarrage et de vérifications plus rapides et d’améliorations de l’interface. Fiabilité renforcée : validation et réinitialisation, pause rapide effaçant l’activité Discord, conservation de la présence par défaut, des horodatages, des paramètres et des profils, meilleure gestion des canaux Stable/Beta, tri sémantique des versions, filtrage des versions prises en charge, téléchargements vérifiés par SHA-256 et installation avec récupération. Les versions Beta intègrent aussi des correctifs Stable testés et des tests de régression. RC.2 ajoute un interrupteur général pour la personnalisation : sa désactivation rétablit l’activité Discord par défaut tout en conservant les réglages personnalisés. Réinitialiser les valeurs restaure aussi l’image principale canonique. Les tests couvrent les configurations avec image principale seule, sans image et avec deux images. L’exécutable devient GTA-RichP.exe, avec migration automatique depuis l’ancien nom.", "El ciclo Beta de v0.5.0 convierte los fundamentos de Presencia personalizada en un editor completo: detalles y estado editables y aplicables a Discord en directo, ajustes persistentes y perfiles con nombre que se pueden crear, cargar, sobrescribir y eliminar. Permite elegir una imagen principal y otra pequeña opcional entre los recursos de Discord o introducirlas manualmente, con textos personalizados y vista previa de las imágenes reales. Añade localización en siete idiomas, notas de versión consolidadas, una página de registros con diagnósticos, inicio y comprobaciones más rápidos y mejoras de interfaz. Refuerza la fiabilidad con validación y restablecimiento, pausa rápida que elimina la actividad de Discord, conservación de la presencia predeterminada, marcas de tiempo, ajustes y perfiles, mejor gestión de canales Stable/Beta, orden semántico de versiones, filtrado de versiones compatibles, descargas verificadas con SHA-256 e instalación con recuperación. Beta también integra correcciones Stable probadas y pruebas de regresión. RC.2 añade un interruptor general: al desactivarlo se restaura la actividad predeterminada de Discord y se conservan los valores personalizados. Restablecer los valores también repara la imagen principal. Las pruebas cubren configuraciones con solo imagen principal, sin imágenes y con ambas imágenes. El ejecutable ahora se llama GTA-RichP.exe y migra automáticamente desde el nombre anterior.", "Der v0.5.0-Beta-Zyklus entwickelt die Grundlagen der benutzerdefinierten Präsenz zu einem vollständigen Editor: Details und Status lassen sich live an Discord übertragen, Einstellungen bleiben erhalten und benannte Profile können erstellt, geladen, überschrieben und gelöscht werden. Haupt- und optionale kleine Discord-Bilder lassen sich aus Assets auswählen oder manuell eingeben, mit eigenen Hover-Texten und einer Vorschau der tatsächlichen Bilder. Ergänzt wurden sieben Sprachen, zusammengefasste Versionshinweise, eine Logs-Seite mit Diagnosen, schnellerer Start und Update-Prüfungen sowie UI-Verbesserungen. Zuverlässigkeitsarbeit umfasst Validierung und Zurücksetzen, schnelles Pausieren mit Entfernen der Discord-Aktivität, Erhalt von Standardpräsenz, Zeitstempeln, Einstellungen und Profilen, bessere Stable-/Beta-Kanäle, semantische Versionssortierung, Filter unterstützter Releases, SHA-256-verifizierte Downloads und sicherere Installation mit Wiederherstellung. Beta enthält außerdem getestete Stable-Korrekturen und Regressionstests. RC.2 ergänzt einen Hauptschalter: Bei Deaktivierung wird die Discord-Standardaktivität wiederhergestellt, während benutzerdefinierte Werte erhalten bleiben. Das Zurücksetzen stellt auch das Hauptbild wieder her. Tests decken Hauptbild allein, keine Bilder und beide Bilder ab. Die Anwendung heißt jetzt GTA-RichP.exe und migriert automatisch vom bisherigen Dateinamen.", "В цикле Beta v0.5.0 основы пользовательского статуса превратились в полноценный редактор: подробности и состояние можно менять и применять в Discord в реальном времени, настройки сохраняются, а именованные профили можно создавать, загружать, перезаписывать и удалять. Основное и дополнительное малое изображения Discord выбираются из ресурсов или вводятся вручную; доступны собственные подсказки и предпросмотр изображений. Добавлены семь языков, объединённые примечания, страница журналов с диагностикой, ускоренный запуск и проверка обновлений, улучшения интерфейса. Надёжность улучшена проверкой данных и сбросом настроек, быстрой паузой с очисткой активности Discord, сохранением стандартного статуса, временных меток, настроек и профилей, улучшенной работой каналов Stable/Beta, семантической сортировкой версий, фильтрацией поддерживаемых выпусков, SHA-256 проверкой загрузок и безопасной установкой с восстановлением. В Beta также включены проверенные исправления Stable и регрессионные тесты. В RC.2 добавлен главный переключатель: при отключении возвращается стандартная активность Discord, а пользовательские значения сохраняются. Сброс также восстанавливает основное изображение. Тесты охватывают режимы с основным изображением, без изображений и с двумя изображениями. Файл приложения теперь называется GTA-RichP.exe; переход со старого имени выполняется автоматически.", "在 v0.5.0 Beta 开发周期中，自定义状态界面基础功能发展为完整编辑器：详情和状态可实时应用到 Discord，设置会持久保存，命名配置文件支持创建、加载、覆盖和删除。Discord 主图和可选小图可从资源中选择或手动输入，支持自定义悬停提示和实际图片预览。新增七种语言、整合版更新说明、后台诊断日志页、更快的启动和更新检查，以及界面优化。可靠性改进包括输入验证和恢复默认值、暂停时快速清除 Discord 活动、保留默认状态、时间戳、用户设置和配置文件、改进 Stable/Beta 通道处理、语义版本排序、过滤受支持版本、SHA-256 下载验证及更安全的安装和恢复。Beta 还整合了经过测试的 Stable 修复并增加回归测试。RC.2 新增自定义状态总开关：关闭后恢复 Discord 默认活动，同时保留自定义设置。恢复默认值也会修复标准主图。测试覆盖仅主图、无图片和双图片配置。Windows 程序现命名为 GTA-RichP.exe，并会从旧文件名自动迁移。", "v0.5.0のBeta開発期間を通じて、カスタムプレゼンスの基礎UIは完全なエディターへ進化しました。詳細とステータスをDiscordへリアルタイムに適用でき、設定は保持され、名前付きプロファイルの作成・読み込み・上書き・削除に対応します。Discordのメイン画像と任意の小画像はアセットから選択または手動入力でき、カスタムホバーテキストと実画像のプレビューも利用できます。7言語対応、統合Patch Notes、診断ログページ、起動と更新確認の高速化、UI改善も追加。入力検証と既定値へのリセット、一時停止時のDiscordアクティビティ消去、既定プレゼンス・タイムスタンプ・設定・プロファイルの保持、Stable/Beta処理の改善、セマンティックなバージョン順序、対応リリースの絞り込み、SHA-256検証、安全な更新と復旧も含まれます。Betaにはテスト済みStable修正と回帰テストも統合されました。RC.2ではカスタマイズ全体のスイッチを追加し、無効にすると保存済みの設定を保持したままDiscordの既定アクティビティに戻ります。既定値へのリセットではメイン画像も復元します。メイン画像のみ、画像なし、2画像の構成をテストしました。実行ファイル名はGTA-RichP.exeとなり、旧名から自動移行します。"}}
    };
    const int index = qBound(0, language, 6);
    return notes.contains(source) ? notes.value(source).value(index, source) : source;
}
class ArrowComboBox final : public QComboBox {
public:
    using QComboBox::QComboBox;

protected:
    void paintEvent(QPaintEvent *event) override {
        QComboBox::paintEvent(event);
        if (!isEnabled()) return;
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setPen(QPen(underMouse() ? QColor("#D8F2EF") : QColor("#AFC2C8"),
                            1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.setBrush(Qt::NoBrush);
        const qreal x = width() - 15.0;
        const qreal y = height() / 2.0;
        QPainterPath arrow;
        arrow.moveTo(x - 4.0, y - 1.5);
        arrow.lineTo(x, y + 2.5);
        arrow.lineTo(x + 4.0, y - 1.5);
        painter.drawPath(arrow);
    }
};

QString patchNoteHtml(const QString &description, bool lightMode = false) {
    const QStringList sentences = description.split(
        QRegularExpression(QStringLiteral("(?<=[.!?])\\s+")), Qt::SkipEmptyParts);
    const QString body = lightMode ? "#172A31" : "#A9BBC1";
    const QString strong = lightMode ? "#101D22" : "#EAF1F3";
    const QString heading = lightMode ? "#172A31" : "#DCE8EB";
    const QString rule = lightMode ? "#D5E0E3" : "#2B414B";
    QString html = QStringLiteral(
        "<div style='color:%1; font-size:12px; line-height:150%;'>"
        "<hr style='border:0; border-top:1px solid %2; margin:2px 0 12px 0;'/>")
        .arg(body, rule);

    if (!sentences.isEmpty()) {
        html += QStringLiteral("<p style='margin:0 0 12px 0;'><b style='color:%1;'>%2</b></p>")
                    .arg(strong, sentences.first().toHtmlEscaped());
    }

    if (sentences.size() > 1) {
        html += QStringLiteral(
            "<p style='margin:0 0 7px 0; color:%1;'><b>What's included in this update</b></p>"
            "<ul style='margin-top:0; margin-bottom:0; padding-left:20px;'>").arg(heading);
        for (int i = 1; i < sentences.size(); ++i) {
            const QString sentence = sentences.at(i).trimmed();
            const int colon = sentence.indexOf(':');
            QString lead;
            QString remainder;
            if (colon > 0 && colon < 64) {
                lead = sentence.left(colon + 1);
                remainder = sentence.mid(colon + 1).trimmed();
            } else {
                const QStringList words = sentence.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);
                const int leadWords = qMin(3, words.size());
                lead = words.mid(0, leadWords).join(' ');
                remainder = words.mid(leadWords).join(' ');
            }
            html += QStringLiteral("<li style='margin:0 0 7px 0; padding-left:3px;'><b style='color:%1;'>%2</b>%3%4</li>")
                        .arg(strong, lead.toHtmlEscaped(),
                             remainder.isEmpty() ? QString() : QStringLiteral(" "),
                             remainder.toHtmlEscaped());
        }
        html += QStringLiteral("</ul>");
    }
    html += QStringLiteral("</div>");
    return html;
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
    QLabel *gameState{}, *discordState{}, *presenceBadge{}, *heroState{};
    QLabel *monitoringState{}, *integrationState{}, *updaterState{};
    QPushButton *presenceToggle{};
    QFrame *sidebar{};
    int logoClickCount = 0;
    bool secretRedSidebar = false;
    QComboBox *languageCombo{};
    QComboBox *channelCombo{};
    QCheckBox *startupCheck{};
    QPlainTextEdit *logView{};
    QSystemTrayIcon *tray{};
    QTimer pollTimer;
    QTimer updaterStatusTimer;
    int language = 0;
    bool backendStarted = false;
    bool exiting = false;
    qint64 startedAt = 0;

    QString text(const QString &source) const { return translated(language, source); }
    void applyTheme(bool light) {
        // Rebuild every themed stylesheet from its original dark definition.
        // Only colours change; geometry, spacing, borders and widget hierarchy stay untouched.
        const QList<QPair<QString,QString>> colours = {
            {"#0B1218","#F3F6F7"}, {"#0D171E","#E8EFF1"},
            {"#151F27","#FFFFFF"}, {"#29343C","#D5E0E3"},
            {"#27323A","#E5ECEE"}, {"#3B4850","#C5D1D5"},
            {"#172832","#FFFFFF"}, {"#2B414B","#B8C8CD"},
            {"#14232B","#EDF2F3"}, {"#243942","#C4D0D4"},
            {"#87939A","#53666E"}, {"#82919A","#53666E"},
            {"#111F27","#FFFFFF"}, {"#111E26","#FFFFFF"}, {"#101C24","#FFFFFF"},
            {"#14242D","#F5F8F9"}, {"#12212A","#FFFFFF"}, {"#172B34","#F0F5F6"},
            {"#192D37","#E8EFF1"}, {"#1A2B34","#E8EFF1"}, {"#1A2B33","#E8EFF1"},
            {"#1A343D","#DDE8EA"}, {"#1B3039","#E4ECEE"}, {"#1D3039","#D8E1E4"},
            {"#20343E","#D7E1E4"}, {"#203640","#D7E1E4"}, {"#223B44","#DDE8EA"},
            {"#243740","#D7E1E4"}, {"#2A414B","#B8C8CD"}, {"#2B414B","#B8C8CD"},
            {"#304650","#B8C8CD"}, {"#35515C","#A9BBC1"},
            {"#17343A","#DDF5F2"}, {"#155B58","#DDF5F2"},
            {"#E9FFFF","#172A31"},
            {"#153B35","#E0F4EC"}, {"#245C4D","#A8D8C8"},
            {"#91A5AD","#52666E"}, {"#91A5AE","#52666E"}, {"#8FA4AD","#64777E"},
            {"#8298A1","#687B82"}, {"#7F969F","#657980"}, {"#718891","#657980"},
            {"#627A84","#657980"}, {"#A9BBC1","#344B53"}, {"#AFC1C6","#344B53"},
            {"#C8D6DA","#344B53"}, {"#DCE8EB","#263C44"}, {"#DCE7EA","#263C44"},
            {"#EAF1F3","#172A31"}, {"#F2F7F8","#14272E"},
            {"#42E0CE","#159F93"}, {"#4AE0D0","#159F93"}, {"#56DCCD","#159F93"},
            {"#66E2D3","#159F93"}, {"#72E6D8","#159F93"}, {"#7BEBDD","#159F93"}
        };
        auto recolour=[&colours](QString css) {
            for(const auto &pair:colours) css.replace(pair.first,pair.second,Qt::CaseInsensitive);
            return css;
        };
        for(QWidget *widget:findChildren<QWidget*>()) {
            if(!widget->property("gtaDarkStyle").isValid())
                widget->setProperty("gtaDarkStyle",widget->styleSheet());
            const QString original=widget->property("gtaDarkStyle").toString();
            widget->setStyleSheet(light?recolour(original):original);
            auto *patchNoteLabel=qobject_cast<QLabel*>(widget);
            if(patchNoteLabel && patchNoteLabel->property("gtaPatchNoteDescription").isValid()) {
                patchNoteLabel->setText(patchNoteHtml(patchNoteLabel->property("gtaPatchNoteDescription").toString(),light));
            }
            auto *overviewLogo=qobject_cast<QLabel*>(widget);
            if(overviewLogo && overviewLogo->property("gtaOverviewLogo").isValid()) {
                QImage image(overviewLogo->property("gtaOverviewLogo").toString());
                if(!image.isNull()) {
                    image=image.convertToFormat(QImage::Format_ARGB32);
                    for(int y=0;y<image.height();++y) {
                        QRgb *line=reinterpret_cast<QRgb*>(image.scanLine(y));
                        for(int x=0;x<image.width();++x) {
                            const QRgb pixel=line[x];
                            const int alpha=qAlpha(pixel);
                            const int red=qRed(pixel), green=qGreen(pixel), blue=qBlue(pixel);
                            // Keep the source alpha mask, discard only its faint fringe,
                            // and recolour every retained pixel. Do not classify pale-looking
                            // icon strokes as a halo: these assets use light grey artwork.
                            const int cleanedAlpha=alpha<105?0:alpha;
                            const QColor ink=light?QColor("#172A31"):QColor("#DCE7EA");
                            line[x]=qRgba(ink.red(),ink.green(),ink.blue(),cleanedAlpha);
                        }
                    }
                    overviewLogo->setPixmap(QPixmap::fromImage(image).scaled(48,48,Qt::KeepAspectRatio,Qt::SmoothTransformation));
                }
            }
            auto *button=qobject_cast<QPushButton*>(widget);
            if(button && button->property("gtaSettingsLogo").isValid()) {
                QImage image(button->property("gtaSettingsLogo").toString());
                if(!image.isNull()) {
                    image=image.convertToFormat(QImage::Format_ARGB32);
                    const QColor ink=light?QColor("#172A31"):QColor("#56DCCD");
                    for(int y=0;y<image.height();++y) {
                        QRgb *line=reinterpret_cast<QRgb*>(image.scanLine(y));
                        for(int x=0;x<image.width();++x) {
                            const int alpha=qAlpha(line[x]);
                            line[x]=qRgba(ink.red(),ink.green(),ink.blue(),alpha);
                        }
                    }
                    button->setIcon(QIcon(QPixmap::fromImage(image)));
                }
            }
            if(button && button->property("gtaSettingsGlyph").isValid()) {
                QPixmap glyph(24,24); glyph.fill(Qt::transparent);
                QPainter painter(&glyph); painter.setRenderHint(QPainter::Antialiasing);
                painter.scale(0.82,0.82);
                QPen pen(light?QColor("#172A31"):QColor("#56DCCD"),1.8,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin);
                painter.setPen(pen); painter.setBrush(Qt::NoBrush);
                if(button->property("gtaSettingsGlyph").toInt()==0) {
                    painter.drawEllipse(QRectF(3,3,18,18));
                    painter.drawLine(12,10,12,16);
                    painter.drawPoint(QPointF(12,7));
                } else {
                    painter.drawEllipse(QRectF(7,7,10,10));
                    painter.drawLine(12,1,12,4); painter.drawLine(12,20,12,23);
                    painter.drawLine(1,12,4,12); painter.drawLine(20,12,23,12);
                    painter.drawLine(4.2,4.2,6.3,6.3); painter.drawLine(17.7,17.7,19.8,19.8);
                    painter.drawLine(4.2,19.8,6.3,17.7); painter.drawLine(17.7,6.3,19.8,4.2);
                }
                painter.end(); button->setIcon(QIcon(glyph));
            }
        }
        if(!property("gtaDarkStyle").isValid())
            setProperty("gtaDarkStyle",styleSheet());
        const QString original=property("gtaDarkStyle").toString();
        setStyleSheet(light?recolour(original):original);
        setProperty("gtaLightMode",light);
        update();
    }
    void applySidebarTheme(bool light) {
        if(!sidebar) return;
        if(secretRedSidebar) {
            sidebar->setStyleSheet(
                "QFrame#sidebar{background:#241018;border-right:1px solid #612431;}"
                "QFrame#sidebar #sidebarStatus{background:#351720;border:1px solid #6B2B3B;border-radius:10px;}"
                "QFrame#sidebar QPushButton#navButton{background:transparent;color:#FF9AAA;border:0;border-radius:8px;text-align:left;padding:12px 13px;font-size:12px;font-weight:600;}"
                "QFrame#sidebar QPushButton#navButton:hover{background:#54202D;color:#FFFFFF;}"
                "QFrame#sidebar QPushButton#navButton[active=\"true\"]{background:#6B2B3B;color:#FFFFFF;border-left:3px solid #FF7185;padding-left:10px;}");
            for(auto *button:nav) { button->style()->unpolish(button); button->style()->polish(button); button->update(); }
            return;
        }
        const QString sidebarStyle = light
            ? "QFrame#sidebar{background:#E8EFF1;border-right:1px solid #C7D3D7;}"
              "QFrame#sidebar #sidebarStatus{background:#FFFFFF;border:1px solid #C8D4D8;border-radius:10px;}"
              "QFrame#sidebar QPushButton#navButton{background:transparent;color:#52666E;border:0;border-radius:8px;text-align:left;padding:12px 13px;font-size:12px;font-weight:600;}"
              "QFrame#sidebar QPushButton#navButton:hover{background:#DCE7EA;color:#172A31;}"
              "QFrame#sidebar QPushButton#navButton[active=\"true\"]{background:#FFFFFF;color:#147F78;border-left:3px solid #35BFB2;padding-left:10px;}"
            : "QFrame#sidebar{background:#0D171E;border-right:1px solid #1D3039;}"
              "QFrame#sidebar #sidebarStatus{background:#111F27;border:1px solid #203640;border-radius:10px;}"
              "QFrame#sidebar QPushButton#navButton{background:transparent;color:#91A5AD;border:0;border-radius:8px;text-align:left;padding:12px 13px;font-size:12px;font-weight:600;}"
              "QFrame#sidebar QPushButton#navButton:hover{background:#14242D;color:#EAF1F3;}"
              "QFrame#sidebar QPushButton#navButton[active=\"true\"]{background:#17343A;color:#4AE0D0;border-left:3px solid #35D6C5;padding-left:10px;}";
        sidebar->setStyleSheet(sidebarStyle);
        for(auto *button:nav) {
            button->style()->unpolish(button);
            button->style()->polish(button);
            button->update();
        }
    }
    void rebuildLanguage() {
        const int current = pages->currentIndex();
        while (pages->count()) { QWidget *w=pages->widget(0); pages->removeWidget(w); w->deleteLater(); }
        pages->addWidget(makeHome()); pages->addWidget(makeLiveActivity()); pages->addWidget(makeCustomPresence()); pages->addWidget(makeSettings()); pages->addWidget(makeNotes()); pages->addWidget(makeLogs());
        const QStringList names={text("Home"),text("Live Activity"),text("Custom Presence"),text("Settings"),text("Patch notes"),text("Logs")};
        for(int i=0;i<nav.size();++i) nav[i]->setText(names.value(i));
        if(languageCombo){languageCombo->blockSignals(true);languageCombo->setCurrentIndex(language);languageCombo->blockSignals(false);}
        if(channelCombo){const auto channelState=request("get_state").value("data").toObject();channelCombo->blockSignals(true);channelCombo->setCurrentIndex(channelState.value("update_channel").toString()=="beta" ? 1 : 0);channelCombo->blockSignals(false);}
        selectPage(current);
        applyTheme(QSettings().value("appearance/light_mode",false).toBool());
        applySidebarTheme(QSettings().value("appearance/light_sidebar",false).toBool());
    }
    QJsonObject request(const QString &command, const QJsonValue &value = QJsonValue()) {
        QTcpSocket socket;
        socket.connectToHost(QHostAddress::LocalHost, 39142);
        if (!socket.waitForConnected(250)) return QJsonObject{{"ok",false},{"error","The GTA RP background service is not responding. Please close and reopen the application."}};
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
            const qint64 remaining = 2500 - responseTimer.elapsed();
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
            QMessageBox::critical(this,"GTA RichP",text("The backend file gta-rp-backend.exe is missing."));
            return false;
        }
        backendStarted = QProcess::startDetached(backend,{"--backend-service"},QCoreApplication::applicationDirPath());
        if (!backendStarted) return false;
        for (int i=0;i<30;i++) {
            QThread::msleep(100);
            if (request("get_state").value("ok").toBool()) return true;
        }
        QMessageBox::critical(this,"GTA RichP",text("The background service could not be started."));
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
        if (heroState) {
            heroState->setText(text(running ? text("Game detected") : text("Waiting for game")));
            heroState->setStyleSheet(running
                ? "background:#153B35;color:#62E0B8;border:1px solid #245C4D;border-radius:8px;padding:6px 12px;font-size:9px;font-weight:700;letter-spacing:1px;"
                : "background:#3A2028;color:#FF8795;border:1px solid #713B48;border-radius:8px;padding:6px 12px;font-size:9px;font-weight:700;letter-spacing:1px;");
        }
        if (gameState) {
            gameState->setText(running ? text("Running") : text("Not detected"));
            gameState->setStyleSheet(running ? "font-size:11px;font-weight:700;color:#5BE09B;" : "font-size:11px;font-weight:700;color:#FF6B78;");
        }
        if (discordState) {
            discordState->setText(connected ? text("Connected") : text("Not connected"));
            discordState->setStyleSheet(connected ? "font-size:11px;font-weight:700;color:#5BE09B;" : "font-size:11px;font-weight:700;color:#FF6B78;");
        }
        if (monitoringState) monitoringState->setText(text("Coming soon"));
        if (integrationState) {
            integrationState->setText(running ? text("Ready") : text("Not ready"));
            integrationState->setStyleSheet(running ? "font-size:10px;font-weight:750;color:#5BE09B;" : "font-size:10px;font-weight:750;color:#FF6875;");
        }
        // Update availability is refreshed on its own slower timer; the
        // normal one-second game poll must never trigger a network request.
        if (presenceBadge) presenceBadge->setText(enabled ? text("Presence enabled") : text("Presence paused"));
        if (presenceBadge) presenceBadge->setText(enabled ? text("Presence enabled") : text("Presence paused"));
        if (presenceToggle) {
            presenceToggle->setText(enabled ? text("Pause presence") : text("Resume presence"));
            presenceToggle->setStyleSheet(enabled ? QString() :
                "QPushButton{background:#7F2632;color:#FFFFFF;border:1px solid #E05B68;border-radius:8px;padding:10px 15px;font-size:11px;font-weight:800;letter-spacing:1px;} QPushButton:hover{background:#96313E;border-color:#FF8795;}");
        }
        if (startupCheck && startupCheck->isChecked()!=s.value("start_with_windows").toBool()) {
            startupCheck->blockSignals(true); startupCheck->setChecked(s.value("start_with_windows").toBool()); startupCheck->blockSignals(false);
        }
    }
    void refreshLogs() {
        if (!logView) return;

        const auto response = request("get_logs");
        QString contents;
        if (!response.value("ok").toBool()) {
            contents = response.value("error").toString();
        } else {
            QStringList lines;
            for (const auto &line : response.value("data").toObject().value("lines").toArray()) {
                lines << line.toString();
            }
            contents = lines.isEmpty()
                ? text("No backend events have been recorded yet.")
                : lines.join("\n");
        }

        if (logView->toPlainText() == contents) return;

        auto *scrollBar = logView->verticalScrollBar();
        const bool wasAtBottom = scrollBar->value() >= scrollBar->maximum() - 2;
        const int previousScrollPosition = scrollBar->value();
        logView->setPlainText(contents);
        if (wasAtBottom) scrollBar->setValue(scrollBar->maximum());
        else scrollBar->setValue(qMin(previousScrollPosition, scrollBar->maximum()));
    }
    void selectPage(int index) {
        pages->setCurrentIndex(index);
        for (int i=0;i<nav.size();++i) {
            nav[i]->setProperty("active",i==index);
            nav[i]->style()->unpolish(nav[i]); nav[i]->style()->polish(nav[i]);
        }
        if (index == 5) refreshLogs();
    }
    QWidget *makeHome() {
        auto *page = new QWidget;
        auto *root = new QVBoxLayout(page);
        root->setContentsMargins(22,18,22,18);
        root->setSpacing(12);

        auto *heading = new QVBoxLayout;
        heading->setSpacing(2);
        heading->addWidget(label(text("Game Session"),"font-size:25px;font-weight:750;color:#F2F7F8;"));
        heading->addWidget(label(text("Monitor GTA VI, manage your presence and access game services."),"font-size:12px;color:#91A5AE;"));
        root->addLayout(heading);

        auto *banner = new HeroBanner;
        banner->setObjectName("homeHero");
        banner->setMinimumHeight(158);
        banner->setMaximumHeight(190);
        auto *heroLayout = new QHBoxLayout(banner);
        heroLayout->setContentsMargins(28,14,26,14);
        auto *heroText = new QVBoxLayout;
        heroText->setSpacing(1);
        auto *callout = label(text("Leonida is calling."),"font-size:38px;font-weight:850;color:#FFFFFF;background:transparent;");
        heroText->addWidget(callout);
        auto *heroHint = label(text("Your GTA VI companion is ready when the game is detected."),"font-size:12px;color:#F1E8F4;");
        heroHint->setStyleSheet("color:#F1E8F4;background:transparent;");
        heroText->addWidget(heroHint);
        heroText->addStretch();
        heroLayout->addLayout(heroText,1);
        auto *vi = label("VI","font-size:43px;font-weight:300;color:#FFFFFF;border:2px solid rgba(255,255,255,180);border-radius:8px;padding:2px 12px;background:rgba(10,12,25,90);");
        vi->setAlignment(Qt::AlignCenter);
        vi->setMaximumWidth(105);
        heroLayout->addWidget(vi,0,Qt::AlignVCenter);
        root->addWidget(banner);

        auto makeStatusCard = [this](QWidget *mark,const QString &title,const QString &initial,const QString &statusStyle,QLabel **statusOut,bool disabled=false) {
            auto *panel = card();
            panel->setMinimumHeight(104);
            if(disabled) panel->setStyleSheet("QFrame#card{background:#151F27;border:1px solid #29343C;border-radius:12px;}");
            auto *layout = new QHBoxLayout(panel);
            layout->setContentsMargins(10,10,10,10);
            layout->setSpacing(9);
            layout->addWidget(mark,0,Qt::AlignVCenter);

            // Keep the title and status as one compact, vertically centred text group.
            auto *copy = new QWidget(panel);
            copy->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
            auto *copyLayout = new QVBoxLayout(copy);
            copyLayout->setContentsMargins(0,0,0,0);
            copyLayout->setSpacing(3);
            auto *titleLabel = label(title,"font-size:11px;font-weight:700;color:#DCE7EA;");
            titleLabel->setWordWrap(false);
            titleLabel->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);
            auto *status = label(initial,statusStyle);
            status->setWordWrap(false);
            status->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);
            copyLayout->addWidget(titleLabel,0,Qt::AlignLeft);
            copyLayout->addWidget(status,0,Qt::AlignLeft);
            layout->addWidget(copy,1,Qt::AlignVCenter);
            if(statusOut) *statusOut=status;
            return panel;
        };

        // The supplied logo PNGs contain a soft white outer halo. Reduce low-alpha
        // pixels while preserving the solid artwork and smooth anti-aliased edges.
        auto cleanLogo = [](const QPixmap &source) {
            if(source.isNull()) return source;
            QImage image = source.toImage().convertToFormat(QImage::Format_ARGB32);
            for(int y=0;y<image.height();++y) {
                QRgb *line = reinterpret_cast<QRgb *>(image.scanLine(y));
                for(int x=0;x<image.width();++x) {
                    const QRgb pixel = line[x];
                    const int alpha = qAlpha(pixel);
                    if(alpha < 145) {
                        line[x] = qRgba(qRed(pixel),qGreen(pixel),qBlue(pixel),0);
                    } else {
                        const int cleanedAlpha = qMin(255,(alpha-145)*255/110);
                        line[x] = qRgba(qRed(pixel),qGreen(pixel),qBlue(pixel),cleanedAlpha);
                    }
                }
            }
            return QPixmap::fromImage(image);
        };
        auto imageMark = [cleanLogo](const QString &resource,int size,const QString &fallback,const QString &style) -> QWidget * {
            auto *holder = new QLabel;
            holder->setFixedSize(size,size);
            holder->setAlignment(Qt::AlignCenter);
            QPixmap pix = cleanLogo(QPixmap(resource));
            if(!pix.isNull()) holder->setPixmap(pix.scaled(size,size,Qt::KeepAspectRatio,Qt::SmoothTransformation));
            else { holder->setText(fallback); holder->setStyleSheet(style); }
            holder->setStyleSheet(holder->styleSheet()+"background:transparent;border:0;");
            return holder;
        };

        auto *statusRow = new QHBoxLayout;
        statusRow->setSpacing(12);
        statusRow->addWidget(makeStatusCard(imageMark(":/home/images.jpg",52,"VI","color:#35D6C5;"),text("Game Status"),text("Not detected"),"font-size:11px;color:#A9BBC1;",&gameState));
        statusRow->addWidget(makeStatusCard(imageMark(":/home/discord-logo.png",48,"D","color:#FFFFFF;background:#5865F2;border-radius:10px;"),text("Discord Rich Presence"),text("Not connected"),"font-size:11px;font-weight:700;color:#FF6B78;",&discordState));
        auto *monitorMark = imageMark(":/home/monitoring.png",48,"∿","font-size:29px;font-weight:700;color:#82919A;background:#27323A;border:1px solid #3B4850;border-radius:12px;");
        statusRow->addWidget(makeStatusCard(monitorMark,text("Monitoring"),text("Coming soon"),"font-size:11px;font-weight:700;color:#87939A;",&monitoringState,true));
        root->addLayout(statusRow);

        auto *overview = card();
        auto *overviewLayout = new QVBoxLayout(overview);
        overviewLayout->setContentsMargins(19,16,19,17);
        overviewLayout->setSpacing(13);
        overviewLayout->addWidget(label(text("System Overview"),"font-size:16px;font-weight:800;color:#F2F7F8;"));
        auto *items = new QHBoxLayout;
        items->setSpacing(15);
        auto addOverviewItem = [items,cleanLogo](const QString &resource,const QString &fallback,const QString &name,const QString &value,const QString &valueColor,QLabel **out=nullptr) {
            auto *item = new QHBoxLayout;
            item->setSpacing(10);
            auto *icon = new QLabel;
            icon->setFixedSize(48,48);
            icon->setAlignment(Qt::AlignCenter);
            icon->setProperty("gtaOverviewLogo",resource);
            const QPixmap pix(resource);
            if(!pix.isNull()) icon->setPixmap(pix.scaled(48,48,Qt::KeepAspectRatio,Qt::SmoothTransformation));
            else icon->setText(fallback);
            icon->setStyleSheet("background:transparent;border:0;");
            auto *copy = new QVBoxLayout;
            copy->setSpacing(3);
            auto *heading = label(name,"font-size:11px;font-weight:700;color:#DCE7EA;");
            heading->setWordWrap(false);
            copy->addWidget(heading);
            auto *status = label(value,QString("font-size:11px;font-weight:750;color:%1;").arg(valueColor));
            copy->addWidget(status);
            item->addWidget(icon);
            item->addLayout(copy);
            items->addLayout(item,1);
            if(out) *out=status;
        };
        addOverviewItem(":/home/gta-vi-integration.png","VI",text("GTA VI Integration"),text("Not ready"),"#FF6875",&integrationState);
        addOverviewItem(":/home/telemetry.png","◉",text("Telemetry"),text("Coming soon 0.6"),"#8B9AA2");
        addOverviewItem(":/home/map-services.png","⌖",text("Map Services"),text("Coming soon"),"#8B9AA2");
        addOverviewItem(":/home/updater.png","↻",text("Updater"),text("Checking…"),"#8B9AA2",&updaterState);
        overviewLayout->addLayout(items);
        root->addWidget(overview);
        auto *presencePanel=card();
        auto *presenceRow=new QHBoxLayout(presencePanel); presenceRow->setContentsMargins(19,12,19,12); presenceRow->setSpacing(10);
        auto *presenceCopy=new QVBoxLayout; presenceCopy->setSpacing(3);
        presenceCopy->addWidget(label(text("Discord Presence"),"font-size:11px;font-weight:700;color:#DCE7EA;"));
        presenceBadge=label(text("Presence enabled"),"font-size:10px;font-weight:700;color:#5BE09B;"); presenceCopy->addWidget(presenceBadge);
        presenceRow->addLayout(presenceCopy); presenceRow->addStretch();
        presenceToggle=action(text("Pause presence"),true);
        connect(presenceToggle,&QPushButton::clicked,this,[this]{const auto r=request("toggle_presence");if(!r.value("ok").toBool()){QMessageBox::warning(this,"GTA RichP",r.value("error").toString());return;}applyState();});
        presenceRow->addWidget(presenceToggle);
        root->addWidget(presencePanel);
        root->addStretch();
        return page;
    }
    QWidget *makeLiveActivity() {
        auto *page=new QWidget; auto *root=new QVBoxLayout(page);
        root->setContentsMargins(34,30,34,28); root->setSpacing(14);
        root->addWidget(label(text("LIVE ACTIVITY  /  BETA"),"color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        root->addWidget(label(text("Live Activity"),"font-size:29px;font-weight:700;color:#F2F7F8;"));
        root->addWidget(label(text("Automatic game activity uses supported telemetry when available. Custom Presence takes priority while enabled."),"font-size:13px;color:#8FA4AD;"));
        const auto initial=request("get_state").value("data").toObject();
        auto *controls=card(); auto *cl=new QVBoxLayout(controls); cl->setContentsMargins(20,18,20,18); cl->setSpacing(12);
        auto *enabled=new QCheckBox(text("Enable Live Activity")); enabled->setChecked(initial.value("automatic_activity_enabled").toBool(false));
        enabled->setStyleSheet("color:#F2F7F8;font-size:13px;font-weight:700;"); cl->addWidget(enabled);
        cl->addWidget(label(text("Custom Presence overrides Live Activity whenever Custom Presence is enabled."),"font-size:11px;color:#8298A1;"));
        auto *mapArea=new QCheckBox(text("Show Map Area")); auto *vehicle=new QCheckBox(text("Show Vehicle Activity")); auto *mission=new QCheckBox(text("Show Mission Status"));
        for(auto *item:{mapArea,vehicle,mission}) { item->setStyleSheet("color:#D8E3E6;font-size:12px;"); cl->addWidget(item); }
        mapArea->setChecked(initial.value("show_map_area").toBool(true)); vehicle->setChecked(initial.value("show_vehicle_activity").toBool(true)); mission->setChecked(initial.value("show_mission_status").toBool(true));
        auto *statusCard=card(); auto *sl=new QVBoxLayout(statusCard); sl->setContentsMargins(20,18,20,18); sl->setSpacing(8);
        sl->addWidget(label(text("TELEMETRY CONNECTION"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        auto *status=label(text(initial.value("telemetry_status").toString("Waiting for compatible game telemetry")),"font-size:13px;font-weight:650;color:#DCE7EA;"); sl->addWidget(status);
        sl->addWidget(label(text("The current integration reports player availability and on-foot or in-vehicle state. Map area and mission details are not yet available."),"font-size:11px;color:#8298A1;"));
        auto updateEnabled=[enabled,mapArea,vehicle,mission](bool active){mapArea->setEnabled(active);vehicle->setEnabled(active);mission->setEnabled(active);}; updateEnabled(enabled->isChecked());
        auto save=[this,enabled,mapArea,vehicle,mission,status]{const auto r=request("set_automatic_activity",QJsonObject{{"enabled",enabled->isChecked()},{"show_map_area",mapArea->isChecked()},{"show_vehicle_activity",vehicle->isChecked()},{"show_mission_status",mission->isChecked()}}); if(!r.value("ok").toBool()){status->setText(r.value("error").toString());status->setStyleSheet("font-size:11px;color:#FF8795;");}};
        connect(enabled,&QCheckBox::toggled,this,[updateEnabled,save](bool active){updateEnabled(active);save();});
        connect(mapArea,&QCheckBox::toggled,this,[save](bool){save();}); connect(vehicle,&QCheckBox::toggled,this,[save](bool){save();}); connect(mission,&QCheckBox::toggled,this,[save](bool){save();});
        auto *timer=new QTimer(page); connect(timer,&QTimer::timeout,this,[this,status]{const auto r=request("get_state");if(r.value("ok").toBool())status->setText(text(r.value("data").toObject().value("telemetry_status").toString("Waiting for compatible game telemetry")));}); timer->start(2000);
        root->addWidget(controls); root->addWidget(statusCard); root->addStretch(); return page;
    }
    QWidget *makeCustomPresence() {
        auto *page=new QWidget;
        auto *root=new QVBoxLayout(page);
        root->setContentsMargins(34,30,34,28);
        root->setSpacing(14);
        root->addWidget(label(text("CUSTOM PRESENCE  /  DISCORD ACTIVITY"),"color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        root->addWidget(label(text("Custom Rich Presence"),"font-size:29px;font-weight:700;color:#F2F7F8;"));
        root->addWidget(label(text("Customise the Details and State shown in your Discord Rich Presence."),"font-size:13px;color:#8FA4AD;"));
        auto *scroll=new QScrollArea; scroll->setWidgetResizable(true); scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setStyleSheet("QScrollArea { background:transparent; border:0; } QScrollArea > QWidget > QWidget { background:transparent; }");
        auto *content=new QWidget; auto *layout=new QVBoxLayout(content);
        layout->setContentsMargins(0,4,8,4); layout->setSpacing(14);
        auto *textCard=card(); auto *textLayout=new QVBoxLayout(textCard);
        textLayout->setContentsMargins(20,18,20,18); textLayout->setSpacing(10);
        const auto initial=request("get_state").value("data").toObject();
        auto *customizationToggle=new QCheckBox(text("Enable Custom Presence customisation"));
        customizationToggle->setStyleSheet("color:#F2F7F8;font-size:13px;font-weight:650;");
        customizationToggle->setChecked(initial.value("custom_presence_enabled").toBool(true));
        textLayout->addWidget(customizationToggle);
        textLayout->addWidget(label(text("When disabled, GTA RichP uses its original default Discord activity and ignores all custom text and images."),"font-size:11px;color:#8298A1;"));
        textLayout->addWidget(label(text("TEXT CONTENT"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        textLayout->addWidget(label(text("Details"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *details=new QLineEdit; details->setPlaceholderText(text("Enter your Discord activity details")); details->setMaxLength(128); textLayout->addWidget(details);
        textLayout->addWidget(label(text("State"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *state=new QLineEdit; state->setPlaceholderText(text("Enter your Discord activity state")); state->setMaxLength(128); textLayout->addWidget(state);
        auto *imageCard=card(); auto *imageLayout=new QVBoxLayout(imageCard);
        imageLayout->setContentsMargins(20,18,20,18); imageLayout->setSpacing(10);
        imageLayout->addWidget(label(text("IMAGE CUSTOMISATION"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        imageLayout->addWidget(label(text("Main Discord image asset"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *largeImageKey=new ArrowComboBox; largeImageKey->setEditable(true); largeImageKey->setInsertPolicy(QComboBox::NoInsert); largeImageKey->lineEdit()->setMaxLength(256); largeImageKey->setPlaceholderText(text("Select or enter an asset key")); imageLayout->addWidget(largeImageKey);
        imageLayout->addWidget(label(text("Choose an uploaded Discord asset or enter its key manually. Leave empty to use the default GTA VI image."),"font-size:11px;color:#8298A1;"));
        imageLayout->addWidget(label(text("Small Discord image asset (optional)"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *smallImageKey=new ArrowComboBox; smallImageKey->setEditable(true); smallImageKey->setInsertPolicy(QComboBox::NoInsert); smallImageKey->lineEdit()->setMaxLength(256); smallImageKey->setPlaceholderText(text("Select or enter a key; empty hides the image")); imageLayout->addWidget(smallImageKey);
        imageLayout->addWidget(label(text("Optional secondary image shown in the lower-right corner of your Discord activity."),"font-size:11px;color:#8298A1;"));
        auto *assetControls=new QHBoxLayout; auto *refreshAssets=action(text("Refresh Discord assets")); auto *assetStatus=label(text("Refresh to load images uploaded to your Discord application."),"font-size:11px;color:#8298A1;"); assetControls->addWidget(refreshAssets); assetControls->addWidget(assetStatus,1); imageLayout->addLayout(assetControls);
        imageLayout->addWidget(label(text("Main image hover text (optional)"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *largeImageText=new QLineEdit; largeImageText->setPlaceholderText(text("Default: Grand Theft Auto VI")); largeImageText->setMaxLength(128); imageLayout->addWidget(largeImageText);
        imageLayout->addWidget(label(text("Small image hover text (optional)"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *smallImageText=new QLineEdit; smallImageText->setPlaceholderText(text("Default: Grand Theft Auto VI")); smallImageText->setMaxLength(128); imageLayout->addWidget(smallImageText);
        imageLayout->addWidget(label(text("These messages appear when someone hovers over each image in Discord. Leave either field empty to use the default game title."),"font-size:11px;color:#8298A1;"));
        details->setText(initial.value("details").toString("Playing Grand Theft Auto VI"));
        state->setText(initial.value("state").toString("Exploring Leonida"));
        largeImageKey->setEditText(initial.value("large_image_key").toString("gta6"));
        smallImageKey->setEditText(initial.value("small_image_key").toString());
        largeImageText->setText(initial.value("large_image_text").toString());
        smallImageText->setText(initial.value("small_image_text").toString());
        auto *presenceActions=new QHBoxLayout;
        auto *applyPresence=action(text("Apply to Discord"),true);
        auto *resetPresence=action(text("Reset to defaults"));
        auto *presenceStatus=label(text("Changes are applied to the live Discord activity while the game is detected."),"font-size:11px;color:#8298A1;");
        presenceActions->addWidget(applyPresence); presenceActions->addWidget(resetPresence); presenceActions->addStretch();
        imageLayout->addLayout(presenceActions); imageLayout->addWidget(presenceStatus);
        connect(customizationToggle,&QCheckBox::toggled,this,[this,customizationToggle,presenceStatus](bool enabled){
            const auto response=request("set_custom_presence_enabled",enabled);
            if(!response.value("ok").toBool()) {
                customizationToggle->blockSignals(true);
                customizationToggle->setChecked(!enabled);
                customizationToggle->blockSignals(false);
                presenceStatus->setText(response.value("error").toString());
                presenceStatus->setStyleSheet("font-size:11px;color:#FF8795;");
                return;
            }
            presenceStatus->setText(text(enabled ? "Custom Presence customisation is enabled." : "Original default Discord activity restored."));
            presenceStatus->setStyleSheet("font-size:11px;color:#35D6C5;");
        });
        connect(resetPresence,&QPushButton::clicked,this,[this,details,state,largeImageKey,smallImageKey,largeImageText,smallImageText,presenceStatus]{
            if(QMessageBox::question(this,text("Reset to defaults"),text("Reset custom presence to the application defaults?"))!=QMessageBox::Yes)return;
            const auto response=request("reset_custom_presence");
            if(!response.value("ok").toBool()){presenceStatus->setText(response.value("error").toString());presenceStatus->setStyleSheet("font-size:11px;color:#FF8795;");return;}
            const auto values=response.value("data").toObject();
            details->setText(values.value("details").toString()); state->setText(values.value("state").toString());
            largeImageKey->setEditText(values.value("large_image_key").toString()); smallImageKey->setEditText(values.value("small_image_key").toString());
            largeImageText->setText(values.value("large_image_text").toString()); smallImageText->setText(values.value("small_image_text").toString());
            presenceStatus->setText(text("Custom presence has been reset to the application defaults."));
            presenceStatus->setStyleSheet("font-size:11px;color:#35D6C5;");
        });
        auto refreshDiscordAssets=[this,largeImageKey,smallImageKey,assetStatus,refreshAssets]{
            refreshAssets->setEnabled(false); assetStatus->setText(text("Loading Discord application assets..."));
            const auto response=request("list_discord_assets"); refreshAssets->setEnabled(true);
            if(!response.value("ok").toBool()) { assetStatus->setText(response.value("error").toString()); return; }
            const QString mainSelection=largeImageKey->currentText(), smallSelection=smallImageKey->currentText();
            largeImageKey->clear(); smallImageKey->clear();
            largeImageKey->addItem(""); smallImageKey->addItem("");
            const auto assets=response.value("data").toObject().value("assets").toArray();
            for(const auto &entry:assets) {
                const QString key=entry.toObject().value("name").toString(); if(key.isEmpty()) continue;
                const QString imageUrl=entry.toObject().value("image_url").toString();
                largeImageKey->addItem(key,imageUrl); smallImageKey->addItem(key,imageUrl);
            }
            largeImageKey->setEditText(mainSelection); smallImageKey->setEditText(smallSelection);
            if(assets.isEmpty()) assetStatus->setText(text("No uploaded image assets found. Upload assets in Discord Developer Portal, then refresh; manual keys are still supported."));
            else assetStatus->setText(text("Loaded %1 Discord image asset(s).").arg(assets.size()));
        };
        connect(refreshAssets,&QPushButton::clicked,this,refreshDiscordAssets);
        connect(applyPresence,&QPushButton::clicked,this,[this,details,state,largeImageKey,smallImageKey,largeImageText,smallImageText,presenceStatus,applyPresence]{
            const QString d=details->text().trimmed(), st=state->text().trimmed(), imageKey=largeImageKey->currentText().trimmed(), smallKey=smallImageKey->currentText().trimmed(), largeHover=largeImageText->text().trimmed(), smallHover=smallImageText->text().trimmed();
            if(d.isEmpty() || st.isEmpty()){presenceStatus->setText(text("Details and State cannot be empty."));presenceStatus->setStyleSheet("font-size:11px;color:#FF8795;");return;}
            if(d.size()>128 || st.size()>128){presenceStatus->setText(text("Each field must be 128 characters or fewer."));presenceStatus->setStyleSheet("font-size:11px;color:#FF8795;");return;}
            if(imageKey.size()>256 || smallKey.size()>256){presenceStatus->setText(text("Image asset keys must be 256 characters or fewer."));presenceStatus->setStyleSheet("font-size:11px;color:#FF8795;");return;}
            if(largeHover.size()>128 || smallHover.size()>128){presenceStatus->setText(text("Image hover text must be 128 characters or fewer."));presenceStatus->setStyleSheet("font-size:11px;color:#FF8795;");return;}
            applyPresence->setEnabled(false); const auto r=request("set_custom_presence",QJsonObject{{"details",d},{"state",st},{"large_image_key",imageKey},{"small_image_key",smallKey},{"large_image_text",largeHover},{"small_image_text",smallHover}}); applyPresence->setEnabled(true);
            presenceStatus->setText(r.value("ok").toBool()?text("Applied! Discord will refresh on the next presence update."):r.value("error").toString());
            presenceStatus->setStyleSheet(r.value("ok").toBool()?"font-size:11px;color:#35D6C5;":"font-size:11px;color:#FF8795;");
        });
        auto *profiles=card(); auto *pl=new QVBoxLayout(profiles);
        pl->setContentsMargins(20,18,20,18); pl->setSpacing(9);
        pl->addWidget(label(text("PROFILES"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        auto *profileRow=new QHBoxLayout; auto *profileCombo=new ArrowComboBox; profileCombo->setMinimumWidth(220);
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
        connect(save,&QPushButton::clicked,this,[this,details,state,largeImageKey,smallImageKey,largeImageText,smallImageText,profileCombo,profileStatus,refreshProfiles]{
            bool accepted=false; const QString name=QInputDialog::getText(this,text("Save profile"),text("Profile name"),QLineEdit::Normal,profileCombo->currentText(),&accepted).trimmed();
            if(!accepted)return; if(name.isEmpty()){profileStatus->setText(text("Profile name cannot be empty."));return;}
            const auto r=request("save_profile",QJsonObject{{"name",name},{"details",details->text().trimmed()},{"state",state->text().trimmed()},{"large_image_key",largeImageKey->currentText().trimmed()},{"small_image_key",smallImageKey->currentText().trimmed()},{"large_image_text",largeImageText->text().trimmed()},{"small_image_text",smallImageText->text().trimmed()}});
            profileStatus->setText(r.value("ok").toBool()?text("Profile saved."):r.value("error").toString()); if(r.value("ok").toBool())refreshProfiles();
        });
        connect(load,&QPushButton::clicked,this,[this,profileCombo,details,state,largeImageKey,smallImageKey,largeImageText,smallImageText,profileStatus]{
            if(profileCombo->currentText().isEmpty())return;
            const auto r=request("load_profile",profileCombo->currentText());
            if(!r.value("ok").toBool()){profileStatus->setText(r.value("error").toString());return;}
            const auto d=r.value("data").toObject(); details->setText(d.value("details").toString());state->setText(d.value("state").toString());
            if(d.contains("large_image_key"))largeImageKey->setEditText(d.value("large_image_key").toString());
            if(d.contains("small_image_key"))smallImageKey->setEditText(d.value("small_image_key").toString());
            if(d.contains("large_image_text"))largeImageText->setText(d.value("large_image_text").toString());
            if(d.contains("small_image_text"))smallImageText->setText(d.value("small_image_text").toString());
            profileStatus->setText(text("Profile loaded. Apply to Discord to publish these changes."));
        });
        connect(remove,&QPushButton::clicked,this,[this,profileCombo,profileStatus,refreshProfiles]{
            const QString name=profileCombo->currentText(); if(name.isEmpty())return;
            if(QMessageBox::question(this,text("Delete profile"),text("Delete this saved profile?"))!=QMessageBox::Yes)return;
            const auto r=request("delete_profile",name); profileStatus->setText(r.value("ok").toBool()?text("Profile deleted."):r.value("error").toString());refreshProfiles();
        });
        auto *preview=card(); auto *previewLayout=new QVBoxLayout(preview);
        previewLayout->setContentsMargins(20,18,20,18); previewLayout->setSpacing(10);
        previewLayout->addWidget(label(text("LIVE PREVIEW"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        auto *discordCard=new QFrame; discordCard->setStyleSheet("QFrame{background:#1E252D;border:1px solid #303943;border-radius:10px;}");
        auto *discordLayout=new QHBoxLayout(discordCard); discordLayout->setContentsMargins(14,14,14,14); discordLayout->setSpacing(12);
        auto *imageColumn=new QVBoxLayout; imageColumn->setContentsMargins(0,0,0,0); imageColumn->setSpacing(5);
        auto *mainImage=new QFrame; mainImage->setFixedSize(88,88); mainImage->setStyleSheet("QFrame{background:#303B47;border:1px solid #526171;border-radius:9px;}");
        auto *mainImageLayout=new QVBoxLayout(mainImage); mainImageLayout->setContentsMargins(5,5,5,5);
        auto *mainImageLabel=label("gta6","font-size:10px;font-weight:700;color:#DCE5ED;background:transparent;border:0;padding:0;");
        mainImageLabel->setAlignment(Qt::AlignCenter); mainImageLabel->setWordWrap(true); mainImageLabel->setFixedSize(76,76); mainImageLayout->addWidget(mainImageLabel);
        auto *smallImage=new QFrame; smallImage->setFixedSize(40,40); smallImage->setStyleSheet("QFrame{background:#465361;border:2px solid #1E252D;border-radius:20px;}");
        auto *smallImageLayout=new QVBoxLayout(smallImage); smallImageLayout->setContentsMargins(3,3,3,3);
        auto *smallImageLabel=label("","font-size:8px;font-weight:700;color:#FFFFFF;background:transparent;border:0;padding:0;");
        smallImageLabel->setAlignment(Qt::AlignCenter); smallImageLabel->setWordWrap(true); smallImageLabel->setFixedSize(32,32); smallImageLayout->addWidget(smallImageLabel);
        imageColumn->addWidget(mainImage); imageColumn->addWidget(smallImage,0,Qt::AlignRight); discordLayout->addLayout(imageColumn);
        auto *activityColumn=new QVBoxLayout; activityColumn->setSpacing(3);
        auto *previewTitle=label(text("Grand Theft Auto VI"),"font-size:14px;font-weight:700;color:#F2F7F8;background:transparent;border:0;padding:0;margin:0;");
        auto *previewDetails=label(details->text(),"font-size:12px;color:#E1E7EC;background:transparent;border:0;padding:0;margin:0;");
        auto *previewState=label(state->text(),"font-size:12px;color:#B5C0CA;background:transparent;border:0;padding:0;margin:0;");
        activityColumn->addWidget(previewTitle);
        activityColumn->addWidget(previewDetails); activityColumn->addWidget(previewState); activityColumn->addStretch();
        discordLayout->addLayout(activityColumn,1); previewLayout->addWidget(discordCard);
        auto *imageNetwork=new QNetworkAccessManager(this);
        auto loadPreviewImage=[imageNetwork](QLabel *target,const QString &url,const QString &fallback){
            target->setProperty("previewImageUrl",url);
            target->setPixmap(QPixmap());
            target->setText(fallback);
            if(url.isEmpty()) return;
            QNetworkRequest networkRequest{QUrl(url)};
            auto *reply=imageNetwork->get(networkRequest);
            QObject::connect(reply,&QNetworkReply::finished,target,[reply,target,url]{
                const QByteArray data=reply->readAll();
                const bool current=target->property("previewImageUrl").toString()==url;
                if(current && reply->error()==QNetworkReply::NoError){
                    QPixmap pixmap;
                    if(pixmap.loadFromData(data)){
                        target->setText(QString());
                        target->setPixmap(pixmap.scaled(target->size(),Qt::KeepAspectRatioByExpanding,Qt::SmoothTransformation));
                    }
                }
                reply->deleteLater();
            });
        };
        auto assetUrlFor=[](QComboBox *combo){
            const QString selected=combo->currentText().trimmed();
            for(int i=0;i<combo->count();++i)
                if(combo->itemText(i)==selected) return combo->itemData(i).toString();
            return QString();
        };
        auto updatePreview=[mainImage,mainImageLabel,smallImage,smallImageLabel,largeImageKey,smallImageKey,largeImageText,smallImageText,loadPreviewImage,assetUrlFor]{
            const QString mainKey=largeImageKey->currentText().trimmed().isEmpty()?QString("gta6"):largeImageKey->currentText().trimmed();
            const QString smallKey=smallImageKey->currentText().trimmed();
            const QString mainTip=largeImageText->text().trimmed().isEmpty()?QString("Grand Theft Auto VI"):largeImageText->text().trimmed();
            const QString smallTip=smallImageText->text().trimmed().isEmpty()?QString("Grand Theft Auto VI"):smallImageText->text().trimmed();
            loadPreviewImage(mainImageLabel,assetUrlFor(largeImageKey),mainKey);
            mainImage->setToolTip(mainTip); mainImageLabel->setToolTip(mainTip);
            smallImage->setVisible(!smallKey.isEmpty());
            if(!smallKey.isEmpty()) loadPreviewImage(smallImageLabel,assetUrlFor(smallImageKey),smallKey);
            else { smallImageLabel->setPixmap(QPixmap()); smallImageLabel->clear(); }
            smallImage->setToolTip(smallTip); smallImageLabel->setToolTip(smallTip);
        };
        connect(details,&QLineEdit::textChanged,previewDetails,&QLabel::setText);
        connect(state,&QLineEdit::textChanged,previewState,&QLabel::setText);
        connect(largeImageKey,&QComboBox::currentTextChanged,this,[updatePreview](const QString &){updatePreview();});
        connect(smallImageKey,&QComboBox::currentTextChanged,this,[updatePreview](const QString &){updatePreview();});
        connect(largeImageText,&QLineEdit::textChanged,this,[updatePreview](const QString &){updatePreview();});
        connect(smallImageText,&QLineEdit::textChanged,this,[updatePreview](const QString &){updatePreview();});
        updatePreview();
        QTimer::singleShot(0,this,refreshDiscordAssets);
        layout->addWidget(preview);
        layout->addWidget(textCard);
        layout->addWidget(imageCard);
        layout->addWidget(profiles);
        layout->addStretch(); scroll->setWidget(content); root->addWidget(scroll,1);
        return page;
    }
    QWidget *makeSettings() {
        auto *page=new QWidget;
        auto *root=new QVBoxLayout(page); root->setContentsMargins(30,26,30,24); root->setSpacing(14);
        root->addWidget(label(text("SETTINGS"),"color:#7F969F;font-size:10px;font-weight:750;letter-spacing:2px;"));
        root->addWidget(label(text("Configure GTA RichP to your preferences."),"font-size:12px;color:#91A5AD;"));
        auto *workspace=new QHBoxLayout; workspace->setSpacing(14);
        auto *menu=card(); menu->setFixedWidth(190);
        auto *menuLayout=new QVBoxLayout(menu); menuLayout->setContentsMargins(9,10,9,10); menuLayout->setSpacing(5);
        auto *contentStack=new QStackedWidget;
        const QStringList sections={text("General"),text("Appearance (BETA)"),text("Telemetry (Coming soon)"),text("Map (Coming soon)"),text("Updater")};
        QList<QPushButton*> sectionButtons;
        auto cleanSettingsLogo = [](const QString &resource) {
            QImage image=QPixmap(resource).toImage().convertToFormat(QImage::Format_ARGB32);
            if(image.isNull()) return QPixmap();
            for(int y=0;y<image.height();++y) {
                QRgb *line=reinterpret_cast<QRgb*>(image.scanLine(y));
                for(int x=0;x<image.width();++x) {
                    const QRgb pixel=line[x];
                    const int alpha=qAlpha(pixel);
                    const int minimum=qMin(qRed(pixel),qMin(qGreen(pixel),qBlue(pixel)));
                    const int maximum=qMax(qRed(pixel),qMax(qGreen(pixel),qBlue(pixel)));
                    if(minimum>218 && maximum-minimum<28) line[x]=qRgba(0,0,0,0);
                    else if(alpha<96) line[x]=qRgba(qRed(pixel),qGreen(pixel),qBlue(pixel),0);
                    else line[x]=qRgba(qRed(pixel),qGreen(pixel),qBlue(pixel),qMin(255,(alpha-96)*255/159));
                }
            }
            return QPixmap::fromImage(image);
        };
        const QStringList sectionIcons={"", "", ":/home/telemetry.png", ":/home/map-services.png", ":/home/updater.png"};
        for(int i=0;i<sections.size();++i){
            auto *button=new QPushButton(sections[i]); button->setCheckable(true); button->setAutoExclusive(false);
            button->setCursor(i==0||i==4?Qt::PointingHandCursor:Qt::ArrowCursor);
            button->setStyleSheet("QPushButton{text-align:left;background:transparent;color:#A9BBC1;border:0;border-radius:7px;padding:10px 12px;font-size:11px;font-weight:650;} QPushButton:checked{background:#155B58;color:#E9FFFF;} QPushButton:disabled{color:#53666E;background:transparent;}");
            if(i==0)button->setProperty("gtaSettingsGlyph",0);
            else if(i==1)button->setProperty("gtaSettingsGlyph",1);
            else if(i>=2) {
                button->setProperty("gtaSettingsLogo",sectionIcons[i]);
                const QPixmap cleaned=cleanSettingsLogo(sectionIcons[i]);
                if(!cleaned.isNull()) button->setIcon(QIcon(cleaned));
            }
            button->setIconSize(QSize(19,19));
            if(i==2||i==3){button->setEnabled(false);button->setToolTip(text("Coming soon — planned for a future release."));}
            sectionButtons.push_back(button); menuLayout->addWidget(button);
        }
        // Connect only after the complete button list exists. Capturing the list
        // inside the construction loop copied a partial list, leaving stale
        // checked states when navigating back from Updater to General.
        for(int i : {0,1,4}) {
            auto *button=sectionButtons[i];
            connect(button,&QPushButton::clicked,this,[contentStack,sectionButtons,i]{
                contentStack->setCurrentIndex(i==0?0:i==4?1:2);
                for(int j=0;j<sectionButtons.size();++j)
                    sectionButtons[j]->setChecked(j==i);
            });
        }
        menu->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Minimum);
        menu->setMaximumHeight(menuLayout->sizeHint().height()+20);
        auto *general=new QWidget; auto *generalLayout=new QVBoxLayout(general); generalLayout->setContentsMargins(4,2,4,2); generalLayout->setSpacing(12);
        generalLayout->addWidget(label(text("General"),"font-size:22px;font-weight:750;color:#F2F7F8;"));
        auto addSetting=[this,generalLayout](const QString &heading,const QString &description,QWidget *control){
            auto *row=card();auto *layout=new QHBoxLayout(row);layout->setContentsMargins(16,12,16,12);layout->setSpacing(12);
            auto *copy=new QVBoxLayout;copy->setSpacing(3);copy->addWidget(label(text(heading),"font-size:12px;font-weight:700;color:#EAF1F3;"));copy->addWidget(label(text(description),"font-size:10px;color:#8FA4AD;"));
            layout->addLayout(copy,1);layout->addWidget(control,0,Qt::AlignVCenter);generalLayout->addWidget(row);
        };
        auto *languageRow=new QWidget;auto *languageLayout=new QHBoxLayout(languageRow);languageLayout->setContentsMargins(0,0,0,0);
        languageCombo=new ArrowComboBox;languageCombo->addItems(languages);languageCombo->setFixedWidth(145);languageLayout->addWidget(languageCombo);
        addSetting(text("Language"),text("Choose the language used throughout the app."),languageRow);
        startupCheck=new QCheckBox;startupCheck->setCursor(Qt::PointingHandCursor);startupCheck->setStyleSheet("QCheckBox::indicator{width:34px;height:18px;border-radius:9px;background:#31434B;} QCheckBox::indicator:checked{background:#35D6C5;} QCheckBox::indicator:unchecked{background:#31434B;}");
        addSetting(text("Start with Windows"),text("Launch GTA RichP automatically when Windows starts."),startupCheck);
        auto *minimiseDummy=new QCheckBox;minimiseDummy->setCursor(Qt::PointingHandCursor);minimiseDummy->setToolTip(text("Visual preview only. System-tray minimise behaviour is not enabled yet."));
        minimiseDummy->setStyleSheet("QCheckBox::indicator{width:34px;height:18px;border-radius:9px;background:#31434B;} QCheckBox::indicator:checked{background:#35D6C5;} QCheckBox::indicator:unchecked{background:#31434B;}");
        addSetting(text("Minimise to system tray"),text("Keep the application running in the background."),minimiseDummy);
        auto *autoUpdates=new QCheckBox;autoUpdates->setCursor(Qt::PointingHandCursor);
        autoUpdates->setStyleSheet("QCheckBox::indicator{width:34px;height:18px;border-radius:9px;background:#31434B;} QCheckBox::indicator:checked{background:#35D6C5;} QCheckBox::indicator:unchecked{background:#31434B;}");
        autoUpdates->setChecked(QSettings().value("updates/automatic_checks",true).toBool());
        addSetting(text("Check for updates automatically"),text("Automatically check for updates on startup."),autoUpdates);
        generalLayout->addStretch();
        auto *appearance=new QWidget;auto *appearanceLayout=new QVBoxLayout(appearance);
        appearanceLayout->setContentsMargins(4,2,4,2);appearanceLayout->setSpacing(12);
        appearanceLayout->addWidget(label(text("Appearance (BETA)"),"font-size:22px;font-weight:750;color:#F2F7F8;"));
        auto *lightMode=new QCheckBox;lightMode->setCursor(Qt::PointingHandCursor);
        lightMode->setStyleSheet("QCheckBox::indicator{width:34px;height:18px;border-radius:9px;background:#31434B;} QCheckBox::indicator:checked{background:#35D6C5;} QCheckBox::indicator:unchecked{background:#31434B;}");
        lightMode->setChecked(QSettings().value("appearance/light_mode",false).toBool());
        auto *themeRow=card();auto *themeLayout=new QHBoxLayout(themeRow);themeLayout->setContentsMargins(16,12,16,12);themeLayout->setSpacing(12);
        auto *themeCopy=new QVBoxLayout;themeCopy->setSpacing(3);
        themeCopy->addWidget(label(text("Light Mode"),"font-size:12px;font-weight:700;color:#EAF1F3;"));
        themeCopy->addWidget(label(text("Switch the application to a brighter colour scheme."),"font-size:10px;color:#8FA4AD;"));
        themeLayout->addLayout(themeCopy,1);themeLayout->addWidget(lightMode,0,Qt::AlignVCenter);
        appearanceLayout->addWidget(themeRow);
        auto *lightSidebar=new QCheckBox;lightSidebar->setCursor(Qt::PointingHandCursor);
        lightSidebar->setStyleSheet(lightMode->styleSheet());
        lightSidebar->setChecked(QSettings().value("appearance/light_sidebar",false).toBool());
        auto *sidebarRow=card();auto *sidebarLayout=new QHBoxLayout(sidebarRow);sidebarLayout->setContentsMargins(16,12,16,12);sidebarLayout->setSpacing(12);
        auto *sidebarCopy=new QVBoxLayout;sidebarCopy->setSpacing(3);
        sidebarCopy->addWidget(label(text("Light Sidebar"),"font-size:12px;font-weight:700;color:#EAF1F3;"));
        sidebarCopy->addWidget(label(text("Use a light sidebar independently of the main application theme."),"font-size:10px;color:#8FA4AD;"));
        sidebarLayout->addLayout(sidebarCopy,1);sidebarLayout->addWidget(lightSidebar,0,Qt::AlignVCenter);
        appearanceLayout->addWidget(sidebarRow);appearanceLayout->addStretch();
        auto *telemetry=placeholderSettingsPage(text("Telemetry"),"Telemetry settings are a UI foundation for a future release.");
        auto *map=placeholderSettingsPage(text("Map"),text("Map settings are a UI foundation for a future release."));
        auto *updater=makeUpdaterSettingsPage();
        contentStack->addWidget(general);contentStack->addWidget(updater);contentStack->addWidget(appearance);
        workspace->addWidget(menu,0,Qt::AlignTop);
        workspace->addWidget(contentStack,1,Qt::AlignTop);
        root->addLayout(workspace,1);
        connect(languageCombo,qOverload<int>(&QComboBox::currentIndexChanged),this,[this](int index){
            auto r=request("set_language",index);if(!r.value("ok").toBool())QMessageBox::warning(this,"GTA RichP",r.value("error").toString());else{language=index;rebuildLanguage();}
        });
        connect(startupCheck,&QCheckBox::toggled,this,[this](bool enabled){
            auto r=request("set_startup",enabled);
            if(!r.value("ok").toBool()){const QString error=r.value("error").toString().isEmpty()?"Windows could not change the startup setting.":r.value("error").toString();startupCheck->blockSignals(true);startupCheck->setChecked(!enabled);startupCheck->blockSignals(false);QMessageBox::critical(this,text("Startup setting"),text(error));}
        });
        connect(autoUpdates,&QCheckBox::toggled,this,[this](bool enabled){QSettings().setValue("updates/automatic_checks",enabled);if(enabled){const auto result=request("check_update");if(updaterState)updaterState->setText(result.value("ok").toBool()?(result.value("data").toObject().value("available").toBool()?"Update available":"Up to date"):"Unavailable");}});
        connect(lightMode,&QCheckBox::toggled,this,[this](bool enabled){QSettings().setValue("appearance/light_mode",enabled);applyTheme(enabled);});
        connect(lightSidebar,&QCheckBox::toggled,this,[this](bool enabled){QSettings().setValue("appearance/light_sidebar",enabled);applySidebarTheme(enabled);});
        sectionButtons[0]->setChecked(true);
        return page;
    }
    QWidget *makeUpdaterSettingsPage() {
        auto *page=new QWidget;auto *layout=new QVBoxLayout(page);layout->setContentsMargins(4,2,4,2);layout->setSpacing(12);
        layout->addWidget(label(text("Updater"),"font-size:22px;font-weight:750;color:#F2F7F8;"));
        layout->addWidget(label(text("Manage update checks and choose the release channel for this installation."),"font-size:11px;color:#8FA4AD;"));
        auto *channelCard=card();auto *channelLayout=new QVBoxLayout(channelCard);channelLayout->setContentsMargins(16,14,16,14);channelLayout->setSpacing(9);
        channelLayout->addWidget(label(text("Update channel"),"font-size:12px;font-weight:700;color:#EAF1F3;"));
        auto *channelRow=new QHBoxLayout;auto *channelInfo=new QVBoxLayout;channelInfo->setSpacing(3);
        channelInfo->addWidget(label(text("Stable and Beta releases"),"font-size:11px;font-weight:650;color:#DCE8EB;"));
        channelInfo->addWidget(label(text("Beta is available only when a supported published build exists."),"font-size:10px;color:#8FA4AD;"));
        channelRow->addLayout(channelInfo,1);
        auto *channelChoice=new ArrowComboBox;channelChoice->setFixedWidth(130);
        const auto availability=request("list_available_channels");const auto available=availability.value("data").toObject();
        const auto state=request("get_state").value("data").toObject();
        const QString installed=state.value("installed_channel").toString("stable");
        channelChoice->addItem(text("Stable"),"stable");
        channelChoice->addItem(text("Beta"),"beta");
        const int betaIndex=channelChoice->findData("beta");
        if(auto *model=qobject_cast<QStandardItemModel*>(channelChoice->model()))if(auto *item=model->item(betaIndex))item->setEnabled(availability.value("ok").toBool()&&available.value("beta").toBool());
        if(installed=="alpha")channelChoice->addItem("Alpha","alpha");
        channelChoice->setCurrentIndex(qMax(0,channelChoice->findData(state.value("update_channel").toString("stable"))));
        channelRow->addWidget(channelChoice);channelLayout->addLayout(channelRow);
        auto *applyChannel=action(text("Apply channel"),true);applyChannel->setFixedWidth(120);
        connect(applyChannel,&QPushButton::clicked,this,[this,channelChoice]{
            const QString value=channelChoice->currentData().toString();
            const auto response=request("set_channel",value);
            if(!response.value("ok").toBool())QMessageBox::warning(this,"Update channel",response.value("error").toString());
            else QMessageBox::information(this,"Update channel",value=="stable"?"Stable selected.":value=="beta"?"Beta selected.":"Alpha selected.");
        });
        channelLayout->addWidget(applyChannel,0,Qt::AlignRight);layout->addWidget(channelCard);
        auto *checkCard=card();auto *checkLayout=new QVBoxLayout(checkCard);checkLayout->setContentsMargins(16,14,16,14);checkLayout->setSpacing(8);
        checkLayout->addWidget(label(text("Update availability"),"font-size:12px;font-weight:700;color:#EAF1F3;"));
        checkLayout->addWidget(label(text("Check the selected channel for a newer supported release."),"font-size:10px;color:#8FA4AD;"));
        auto *checkButton=action(text("Check for updates"),true);checkButton->setFixedWidth(150);
        connect(checkButton,&QPushButton::clicked,this,[this]{
            const auto checked=request("check_update");
            if(!checked.value("ok").toBool()){QMessageBox::warning(this,text("Update check"),checked.value("error").toString());return;}
            const auto data=checked.value("data").toObject();
            if(!data.value("available").toBool()){QMessageBox::information(this,text("GTA RichP"),text("You are already using the latest available release on this channel."));return;}
            if(QMessageBox::question(this,text("Update available"),text("Version ")+data.value("tag").toString()+text(" is available. Download and install it now?"))==QMessageBox::Yes){
                const auto installed=request("install_update",QCoreApplication::applicationPid());
                if(installed.value("ok").toBool()){QMessageBox::information(this,text("Updater"),installed.value("data").toObject().value("message").toString());exiting=true;request("shutdown");qApp->quit();}
                else QMessageBox::warning(this,text("Update failed"),installed.value("error").toString());
            }
        });
        checkLayout->addWidget(checkButton,0,Qt::AlignLeft);layout->addWidget(checkCard);
        layout->addWidget(label(text("Version selection and downgrade controls will be introduced as the updater evolves."),"font-size:10px;color:#718891;"));
        layout->addStretch();return page;
    }
    QWidget *placeholderSettingsPage(const QString &heading,const QString &description) {
        auto *page=new QWidget;auto *layout=new QVBoxLayout(page);layout->setContentsMargins(4,2,4,2);layout->setSpacing(12);
        layout->addWidget(label(text(heading),"font-size:22px;font-weight:750;color:#F2F7F8;"));
        auto *panel=card();auto *panelLayout=new QVBoxLayout(panel);panelLayout->setContentsMargins(18,16,18,16);
        panelLayout->addWidget(label(text(description),"font-size:11px;color:#8FA4AD;"));
        layout->addWidget(panel);layout->addStretch();return page;
    }
    QWidget *makeNotes() {
        auto *page=new QWidget; auto *root=new QVBoxLayout(page);
        root->setContentsMargins(34,30,34,28); root->setSpacing(14);
        // makeNotes() is constructed before applyTheme() during startup, so read
        // the persisted preference directly instead of relying on the theme property.
        const bool lightNotes=QSettings().value("appearance/light_mode",false).toBool();
        root->addWidget(label(text("RELEASE NOTES  /  CHANGE HISTORY"),lightNotes?"color:#52666E;font-size:10px;font-weight:700;letter-spacing:2px;":"color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
        root->addWidget(label(text("What's new"),lightNotes?"font-size:29px;font-weight:700;color:#172A31;":"font-size:29px;font-weight:700;color:#F2F7F8;"));

        auto *scroll=new QScrollArea; scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        scroll->setStyleSheet("QScrollArea { background:transparent; border:0; } QScrollArea > QWidget > QWidget { background:transparent; }");
        auto *list=new QWidget; auto *items=new QVBoxLayout(list);
        items->setContentsMargins(0,2,8,2); items->setSpacing(12);
        const QList<QPair<QString,QString>> notes={
            {"v0.6.0-beta.1 · Seven-language localisation refresh","Refreshed translations across the main application workspaces and controls in English, French, Spanish, German, Russian, Chinese and Japanese. Updated Live Activity, Custom Presence, Settings, navigation, status labels and common actions so language selection is applied consistently across the Beta interface. Existing telemetry scope and Custom Presence priority are unchanged."},
            {"v0.6.0-beta.1  ·  Live Activity foundation","Introduced the Live Activity workspace and the Enable Live Activity control, with Custom Presence retaining priority. Added the selected game telemetry foundation and bundled game-side runtime to the Beta build. The current integration reports player availability and on-foot or in-vehicle state; map area and mission details are not yet available. Moved Discord Presence pause and resume controls into Home under System Overview and removed the standalone Presence page. Added an independent Light Sidebar preference that does not change the main application theme. This is a Beta development build, not a Stable release."},
            {"Next phase  ·  v0.6.x Beta","The next development phase will take place on the Beta channel (develop). It will bring the live GTA VI telemetry and Rich Presence work currently being explored in the separate Alpha channel into Beta for integration, testing and validation. Alpha remains a separate experimental channel; this work will not be promoted to Stable until it has been validated and explicitly approved."},
            {"v0.5.9  ·  Settings and interface consistency foundation","Introduced a dedicated Settings workspace with General, Appearance, Telemetry, Map and Updater sections. General includes language selection, Start with Windows and automatic update-check preferences; the minimise-to-system-tray control is clearly marked as a placeholder and is not yet functional. Appearance is labelled BETA and introduces an application-wide Light Mode toggle that applies immediately and persists between launches, with Dark Mode remaining the default. Telemetry and Map remain disabled Coming Soon foundations. Refined Settings navigation so only the active section is highlighted, added and aligned section artwork, and tightened the Settings panel layout. Improved Light Mode contrast and readability across Custom Rich Presence input fields, Patch Notes, selected Settings navigation and Home System Overview artwork, while preserving the original Dark Mode presentation. The existing updater controls remain available for update checks and release-channel management; expanded version-selection and downgrade management remain future work."},
            {"v0.5.8  ·  Home dashboard and interface foundation","Introduced the redesigned Home dashboard as the foundation for the wider multi-page interface refresh. Added the Leonida sunset hero banner, Game Status, Discord Rich Presence and Monitoring cards, and a System Overview for GTA VI Integration, Telemetry, Map Services and Updater status. Added dedicated artwork for the dashboard cards and overview items, integrated the GTA RichP palm-tree branding into the application sidebar and Windows application icons, and refined card layout, logo sizing and title/status alignment. Improved the banner image presentation when the window is resized. Cleaned up the soft white halo around the Home logos while retaining the original artwork. Monitoring, telemetry and map functionality remain planned work; this release provides their UI foundations only. Launcher and updater improvements remain ongoing and will continue in later updates."},
            {"v0.5.7-hf1  ·  Release workflow branding verification","Fixed a false-positive failure in the Windows release workflow. The generated Visual Studio project contains channel-specific definitions for multiple build configurations, so checking the entire project file incorrectly flagged Stable builds. The workflow now verifies the compiled executable's actual Stable, Beta or Alpha branding. No application behaviour or features have changed."},
            {"v0.5.7  ·  Repository, documentation and packaging cleanup","Focused maintenance release. Reorganised project documentation and release notes, refreshed the README and roadmap links, and cleaned up the Windows portable package to include only the required application files and runtime dependencies. Updated GitHub Actions dependencies to Node.js 24. No new application features; existing Stable functionality is preserved."},
            {translated(language,"v0.5.6 · Updater controls and channel availability"),translated(language,"Moved updater controls into a compact panel at the bottom-left of the sidebar. Added a direct manual update check with confirmation before installation. Beta channel selection is available only when GitHub has a supported published Beta release with a portable ZIP package. Existing Alpha opt-in and channel protections are preserved. No unrelated application features are included.")},
            {translated(language,"v0.5.5 HF1 · Stable-to-Alpha handoff and updater reliability"),translated(language,"Fixed the Stable-to-Alpha update handoff. A Stable installation that has explicitly opted into Alpha now keeps the selected Alpha channel through the installation step, allowing the updater to install the discovered experimental release instead of incorrectly checking Stable again. This is a minimal maintenance hotfix; it does not add new application features. v0.5.5 HF1 is the minimum supported Stable version for the corrected Alpha opt-in path.")},
            {translated(language,"v0.5.5 · Channel identity and updater reliability"),translated(language,"Release channel identity now follows the installed package, not a saved update preference. Installing or downgrading to a Stable release switches the update preference to Stable while preserving the rest of your settings. Legacy Stable hotfixes such as v0.5.3-hf1 remain Stable even if an older preference says Beta. The backend and updater use package metadata and version information to distinguish Stable, Beta and Alpha. The Windows build pipeline now embeds the resolved release channel in the Rust services. No live GTA VI telemetry is included.")},
            {translated(language,"v0.5.4 · Game Session and Alpha updater"),translated(language,"Refined the Game Session layout and status hierarchy. Added a deliberate Alpha opt-in for Stable users. Alpha releases are separate from Stable and Beta; once Alpha is installed, updates are restricted to newer Alpha builds. The backend and updater helper block Alpha-to-Stable/Beta switches and Alpha downgrades. Existing Stable/Beta update paths remain available. No live GTA VI telemetry is included.")},
            {"v0.5.3 HF1  ·  Updater, detection and compatibility baseline","HF1 improves GTA VI detection and updater reliability. Important: install v0.5.3 HF1 manually by downloading the portable ZIP from the GitHub release and extracting it over the existing installation. The in-app update from older versions may fail, so do not rely on it for this one-time upgrade. HF1 includes an updater compatibility change intended to support future in-app updates, but this cannot be fully verified until the next Stable release, v0.5.4, is available and the HF1-to-v0.5.4 update has been tested. Until then, future in-app update compatibility remains unverified. v0.5.3 HF1 is the minimum supported Stable version. Older Stable and Beta releases are no longer offered in the in-app version selector; older GitHub releases remain available for historical reference."},
            {"v0.5.3  ·  Modern dropdowns and clearer controls","Dropdown menus across the application have been refreshed with a consistent modern appearance, improved spacing, borders, hover and selected states. A visible down arrow now makes it clear that each selector can be opened. The update covers language, update channel, version history, profiles and Discord image asset selectors. Existing selection behaviour, translations and Stable/Beta channel handling are preserved."},
            {"v0.5.2  ·  Custom Presence workspace redesign","The Custom Presence workspace has been redesigned for a clearer workflow. Live Preview now appears at the top, followed by separate Text Content and Image Customisation sections, with Profiles kept in their own section. The preview now loads and displays the actual Discord application images instead of only showing asset keys, including refreshed asset selections. Preview text has cleaner spacing and no distracting outlines. The layout and labels are available in all seven supported languages."},
            {"v0.5.1  ·  Live logs and session cleanup","Fixed log session handling so each backend launch starts with a fresh log file. The Logs page now refreshes automatically while open, without a manual refresh button, and preserves your scroll position unless you are already at the bottom."},
            {"v0.5.0  ·  Custom Rich Presence and application reliability","Across the v0.5.0 Beta development cycle, the application grew from the Custom Presence interface foundations into a complete editor. Details and State can be customised and applied to Discord live; values persist across restarts and can be saved in named profiles. Users can create, load, overwrite and delete profiles. Main and optional small Discord images can be selected from uploaded application assets or entered manually, with custom hover text and a live preview that renders the actual images. Image settings are saved with profiles and changes apply without restarting. The release also adds seven-language localisation across the Custom Presence experience, consolidated Patch Notes, a dedicated Logs page with backend diagnostics, faster startup and release checks, and interface refinements. Reliability work includes safer settings/profile handling, input validation and reset-to-defaults, prompt pause/resume with Discord activity cleared while paused, preserved default presence and timestamps, improved Stable/Beta channel handling, newest-first semantic version ordering, supported-release filtering, verified downloads with SHA-256, settings preservation and safer updater installation/rollback. Beta builds also integrated tested Stable maintenance fixes and regression coverage. RC.2 adds a master switch for Custom Presence: disabling customisation restores the original default Discord activity while retaining saved custom values. Restore Defaults also repairs the canonical main image. Final tests cover main-only, no-image and dual-image configurations. The Windows application is now named GTA-RichP.exe, with automatic migration from the previous executable name."},
            {"v0.4.8-hotfix2  ·  Stable branding fix confirmed","Final Stable branding correction. The green STABLE badge and standard GTA RP by Sam window title were verified in the Windows portable build. The fix is merged into the main branch on GitHub, and Windows CI now explicitly verifies the Stable/Beta build channel before packaging."},
            {"v0.4.8-hotfix1  ·  Stable branding and patch-note correction","Corrected the Windows Stable build configuration so production builds no longer inherit Beta branding. Stable builds show the green STABLE badge and no [BETA] window-title suffix. Added the missing recent release history to this page."},
            {"v0.4.8  ·  Stable channel identity","Introduced the green STABLE badge for production builds while keeping the purple BETA badge exclusive to Beta builds."},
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
            const QString noteTitle = translatedNote(language, entry.first);
            const QString noteDescription = translatedNote(language, entry.second);
            auto *title=new QPushButton(QString::fromUtf8("▸  ")+noteTitle);
            title->setCheckable(true); title->setChecked(false); title->setStyleSheet("QPushButton{text-align:left;background:transparent;border:0;padding:2px;color:#35D6C5;font-size:13px;font-weight:700;} QPushButton:hover{color:#7BEBDD;}");
            auto *description=label(patchNoteHtml(noteDescription,lightNotes));
            description->setProperty("gtaPatchNoteDescription",noteDescription);
            description->setTextFormat(Qt::RichText);
            description->setTextInteractionFlags(Qt::TextSelectableByMouse);
            title->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Minimum);
            description->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Minimum);
            description->hide();
            connect(title,&QPushButton::toggled,this,[this,title,description,entry](bool expanded){
                title->setText(QString::fromUtf8(expanded?"▾  ":"▸  ")+translatedNote(language, entry.first));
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
        logView=new QPlainTextEdit; logView->setReadOnly(true); logView->setMaximumBlockCount(250);
        logView->setStyleSheet("QPlainTextEdit{background:#101C24;border:1px solid #20343E;border-radius:10px;padding:12px;color:#A9BBC1;font-family:Consolas;font-size:11px;}");
        root->addWidget(logView,1);
        return page;
    }
    void setupTray() {
        tray=new QSystemTrayIcon(QIcon(QDir(QCoreApplication::applicationDirPath()).filePath("icon.ico")),this);
        auto *menu=new QMenu(this); auto *open=menu->addAction(text("Open GTA RichP")); auto *quit=menu->addAction(text("Exit"));
        connect(open,&QAction::triggered,this,[this]{show();raise();activateWindow();});
        connect(quit,&QAction::triggered,this,[this]{exiting=true;request("shutdown");qApp->quit();});
        tray->setContextMenu(menu);tray->setToolTip("GTA RichP");tray->show();
        connect(tray,&QSystemTrayIcon::activated,this,[this](QSystemTrayIcon::ActivationReason reason){if(reason==QSystemTrayIcon::Trigger){show();raise();activateWindow();}});
    }
protected:
    bool eventFilter(QObject *watched, QEvent *event) override {
        if(watched && event && event->type()==QEvent::MouseButtonPress) {
            auto *logo=qobject_cast<QLabel*>(watched);
            if(logo && logo->cursor().shape()==Qt::PointingHandCursor) {
                ++logoClickCount;
                if(logoClickCount>=5) {
                    logoClickCount=0;
                    secretRedSidebar=!secretRedSidebar;
                    applySidebarTheme(QSettings().value("appearance/light_sidebar",false).toBool());
                }
                return true;
            }
        }
        return QMainWindow::eventFilter(watched,event);
    }
    void closeEvent(QCloseEvent *event) override {
        if(!exiting && tray && tray->isVisible()){hide();event->ignore();tray->showMessage("GTA RichP","The application is still running in the system tray.",QSystemTrayIcon::Information,1800);}
        else event->accept();
    }
public:
    Window() {
        setWindowIcon(QIcon(QDir(QCoreApplication::applicationDirPath()).filePath("icon.ico")));
#ifdef GTA_RP_ALPHA
        setWindowTitle("GTA RichP [ALPHA]");
#elif defined(GTA_RP_BETA)
        setWindowTitle("GTA RichP [BETA]");
#else
        setWindowTitle("GTA RichP");
#endif
        resize(1120,760);setMinimumSize(900,650);
        if(!startBackend())QTimer::singleShot(0,qApp,&QCoreApplication::quit);
        const auto initialState=request("get_state");
        if(initialState.value("ok").toBool()) language=initialState.value("data").toObject().value("language").toInt();
        auto *central=new QWidget;auto *outer=new QHBoxLayout(central);outer->setContentsMargins(0,0,0,0);outer->setSpacing(0);
        sidebar=new QFrame;sidebar->setObjectName("sidebar");sidebar->setFixedWidth(226);
        auto *side=sidebar;
        auto *sl=new QVBoxLayout(side);sl->setContentsMargins(18,24,18,18);sl->setSpacing(8);
        auto *brand=new QHBoxLayout;auto *mark=new QLabel;mark->setFixedSize(40,40);mark->setAlignment(Qt::AlignCenter);mark->setPixmap(QPixmap(":/branding/gta-richp-logo.png").scaled(40,40,Qt::KeepAspectRatio,Qt::SmoothTransformation));
        auto *brandText=new QVBoxLayout;brandText->setSpacing(0);
        brandText->addWidget(label("GTA","font-size:15px;font-weight:800;color:#F2F7F8;letter-spacing:1px;"));
        brandText->addWidget(label("RichP","font-size:15px;font-weight:800;color:#42E0CE;letter-spacing:1px;"));
        QString shownVersion=QString::fromLatin1(GTA_RP_VERSION);
#ifdef GTA_RP_ALPHA
        shownVersion="Alpha."+shownVersion.section("-alpha.",1).replace("hotfix","hf");
#elif defined(GTA_RP_BETA)
        shownVersion="Beta."+shownVersion.section("-beta.",1);
#else
        shownVersion="v"+shownVersion;
#endif
        brandText->addWidget(label(shownVersion,"font-size:9px;color:#7F969F;letter-spacing:1px;margin-top:3px;"));
        mark->setCursor(Qt::PointingHandCursor);
        mark->installEventFilter(this);
        brand->addWidget(mark);brand->addSpacing(10);brand->addLayout(brandText);
#ifdef GTA_RP_BETA
        auto *betaBadge=label("BETA","background:#8B5CF6;color:#FFFFFF;border-radius:6px;padding:5px 7px;font-size:9px;font-weight:800;letter-spacing:1px;"); brand->addWidget(betaBadge,0,Qt::AlignTop);
#else
        auto *stableBadge=label("STABLE","background:#176B45;color:#FFFFFF;border-radius:6px;padding:5px 7px;font-size:9px;font-weight:800;letter-spacing:1px;"); brand->addWidget(stableBadge,0,Qt::AlignTop);
#endif
        brand->addStretch();sl->addLayout(brand);sl->addSpacing(38);
        sl->addWidget(label(text("WORKSPACE"),"font-size:9px;font-weight:700;color:#627A84;letter-spacing:1.8px;padding-left:10px;padding-bottom:7px;"));
        pages=new QStackedWidget;const QStringList names={text("Home"),text("Live Activity"),text("Custom Presence"),text("Settings"),text("Patch notes"),text("Logs")};
        for(int i=0;i<names.size();++i){auto *b=new QPushButton(names[i]);b->setObjectName("navButton");b->setCheckable(true);b->setCursor(Qt::PointingHandCursor);nav.push_back(b);sl->addWidget(b);connect(b,&QPushButton::clicked,this,[this,i]{selectPage(i);});}
        auto *updatePanel=new QFrame; updatePanel->setObjectName("sidebarStatus");
        auto *updateLayout=new QVBoxLayout(updatePanel); updateLayout->setContentsMargins(12,11,12,11); updateLayout->setSpacing(7);
        updateLayout->addWidget(label(text("UPDATER"),"font-size:9px;font-weight:800;color:#718891;letter-spacing:1.5px;"));
        auto *updateRow=new QHBoxLayout;
        auto *updateText=new QVBoxLayout; updateText->setSpacing(2);
        updateText->addWidget(label(text("Automatic updates"),"font-size:11px;font-weight:700;color:#DCE8EB;"));
        updateText->addWidget(label(text("Checks at startup and exit"),"font-size:9px;color:#8298A1;"));
        updateRow->addLayout(updateText,1);
        auto *manageButton=new QPushButton("Manage"); manageButton->setFixedSize(72,28); manageButton->setCursor(Qt::PointingHandCursor);
        manageButton->setStyleSheet("QPushButton{background:#1B3039;border:1px solid #35515C;border-radius:7px;color:#56DCCD;font-size:10px;font-weight:700;padding:0;} QPushButton:hover{background:#24444B;border-color:#4A8B88;}");
        auto *manageMenu=new QMenu(manageButton);
        QAction *checkNow=manageMenu->addAction("Check for updates now");
        connect(checkNow,&QAction::triggered,this,[this]{
            const auto checked=request("check_update");
            if(!checked.value("ok").toBool()){QMessageBox::warning(this,text("Update check"),checked.value("error").toString());return;}
            const auto data=checked.value("data").toObject();
            if(!data.value("available").toBool()){QMessageBox::information(this,"GTA RichP",text("You are already using the latest available release on this channel."));return;}
            if(QMessageBox::question(this,"Update available","Version "+data.value("tag").toString()+" is available. Download and install it now?")==QMessageBox::Yes){
                const auto installed=request("install_update",QCoreApplication::applicationPid());
                if(installed.value("ok").toBool()){QMessageBox::information(this,text("Updater"),installed.value("data").toObject().value("message").toString());exiting=true;request("shutdown");qApp->quit();}
                else QMessageBox::warning(this,text("Update failed"),installed.value("error").toString());
            }
        });
        manageMenu->addSeparator();
        const auto channelState=request("get_state").value("data").toObject();
        const QString installedChannel=channelState.value("installed_channel").toString("stable");
        const auto availability=request("list_available_channels");
        const auto available=availability.value("data").toObject();
        auto *channels=manageMenu->addMenu("Update channel");
        auto addChannel=[this,channels](const QString &name,const QString &value){
            QAction *item=channels->addAction(name);
            connect(item,&QAction::triggered,this,[this,value]{
                const auto response=request("set_channel",value);
                if(!response.value("ok").toBool()) QMessageBox::warning(this,"Update channel",response.value("error").toString());
                else QMessageBox::information(this,"Update channel",value=="stable"?"Stable selected.":value=="beta"?"Beta selected.":"Alpha selected.");
            });
        };
        addChannel("Stable","stable");
        if(installedChannel=="alpha") addChannel("Alpha","alpha");
        else if(installedChannel=="stable" || installedChannel=="beta"){
            QAction *beta=channels->addAction(text("Beta"));
            const bool betaAvailable=availability.value("ok").toBool() && available.value("beta").toBool();
            beta->setEnabled(betaAvailable);
            beta->setToolTip(betaAvailable?"Use published Beta releases.":"No supported published Beta release with a portable ZIP is currently available.");
            connect(beta,&QAction::triggered,this,[this]{
                const auto response=request("set_channel","beta");
                if(!response.value("ok").toBool()) QMessageBox::warning(this,"Update channel",response.value("error").toString());
                else QMessageBox::information(this,"Update channel","Beta selected.");
            });
        }
        if(installedChannel=="stable"){
            QAction *joinAlpha=manageMenu->addAction("Join Alpha...");
            connect(joinAlpha,&QAction::triggered,this,[this]{
                if(QMessageBox::question(this,"Alpha opt-in","Alpha is experimental and may contain bugs. Once installed, updates stay on Alpha. Continue?")!=QMessageBox::Yes)return;
                const auto response=request("opt_in_alpha");
                if(!response.value("ok").toBool()) QMessageBox::warning(this,"Alpha opt-in",response.value("error").toString());
                else QMessageBox::information(this,"Alpha selected","Alpha is selected. Check for updates to install it.");
            });
        }
        manageButton->setMenu(manageMenu); updateRow->addWidget(manageButton); updateLayout->addLayout(updateRow);
        sl->addStretch(); sl->addWidget(updatePanel);
        auto *content=new QWidget;auto *cr=new QVBoxLayout(content);cr->setContentsMargins(0,0,0,0);cr->addWidget(pages);
        pages->addWidget(makeHome());pages->addWidget(makeLiveActivity());pages->addWidget(makeCustomPresence());pages->addWidget(makeSettings());pages->addWidget(makeNotes());pages->addWidget(makeLogs());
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
            QComboBox {
                background:#14242D;
                color:#EAF1F3;
                border:1px solid #304650;
                border-radius:9px;
                padding:9px 34px 9px 12px;
                min-height:18px;
                selection-background-color:#24534F;
            }
            QComboBox:hover {
                background:#192D37;
                border-color:#42636C;
            }
            QComboBox:focus {
                background:#172B34;
                border:1px solid #35AFA5;
            }
            QComboBox:disabled {
                color:#71858D;
                background:#111E25;
                border-color:#243740;
            }
            QComboBox::drop-down {
                subcontrol-origin:padding;
                subcontrol-position:top right;
                width:30px;
                border-left:1px solid #2A414B;
                border-top-right-radius:8px;
                border-bottom-right-radius:8px;
                background:transparent;
            }
            QComboBox::drop-down:hover {
                background:#203943;
                border-left-color:#42636C;
            }
            QComboBox QAbstractItemView {
                background:#12212A;
                color:#DCE8EB;
                border:1px solid #35515C;
                border-radius:9px;
                padding:6px;
                outline:0;
                selection-background-color:#1C4545;
                selection-color:#66E2D3;
            }
            QComboBox QAbstractItemView::item {
                min-height:20px;
                padding:8px 11px;
                border:0;
                border-radius:5px;
                background:transparent;
            }
            QComboBox QAbstractItemView::item:hover {
                background:#1A343D;
                color:#F2F7F8;
            }
            QComboBox QAbstractItemView::item:selected {
                background:#1C4545;
                color:#72E6D8;
            }
            QComboBox:editable {
                padding:0;
            }
            QComboBox:editable QLineEdit {
                background:transparent;
                color:#EAF1F3;
                border:0;
                border-radius:8px;
                padding:9px 10px;
                selection-background-color:#24534F;
            }
            QComboBox:editable QLineEdit:focus {
                background:transparent;
                border:0;
            }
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
        applyTheme(QSettings().value("appearance/light_mode",false).toBool());
        applySidebarTheme(QSettings().value("appearance/light_sidebar",false).toBool());
        setupTray();
        const auto finalChannelState=request("get_state").value("data").toObject();
        if(channelCombo){channelCombo->blockSignals(true);channelCombo->setCurrentIndex(finalChannelState.value("update_channel").toString()=="beta" ? 1 : 0);channelCombo->blockSignals(false);}
        connect(&pollTimer,&QTimer::timeout,this,[this]{
            applyState();
            if (pages && pages->currentIndex() == 5) refreshLogs();
        });
        pollTimer.start(1000);
        auto refreshUpdater = [this] {
            if (!updaterState) return;
            const auto update = request("check_update");
            if (!update.value("ok").toBool()) {
                updaterState->setText(text("Unavailable"));
                updaterState->setStyleSheet("font-size:10px;font-weight:750;color:#FF6875;");
            } else if (update.value("data").toObject().value("available").toBool()) {
                updaterState->setText(text("Update available"));
                updaterState->setStyleSheet("font-size:10px;font-weight:750;color:#F5C76A;");
            } else {
                updaterState->setText(text("Up to date"));
                updaterState->setStyleSheet("font-size:10px;font-weight:750;color:#5BE09B;");
            }
        };
        connect(&updaterStatusTimer,&QTimer::timeout,this,[this,refreshUpdater]{if(QSettings().value("updates/automatic_checks",true).toBool())refreshUpdater();});
        updaterStatusTimer.start(60000);
        if(QSettings().value("updates/automatic_checks",true).toBool())refreshUpdater();
        else if(updaterState)updaterState->setText(text("Automatic checks off"));
        applyState();
        if(languageCombo){languageCombo->blockSignals(true);languageCombo->setCurrentIndex(language);languageCombo->blockSignals(false);}
    }
};

int main(int argc,char **argv) {
    QApplication app(argc,argv);app.setOrganizationName("GTA RichP");app.setApplicationName("GTA RichP");app.setQuitOnLastWindowClosed(false);
    Window window;window.show();return app.exec();
}
