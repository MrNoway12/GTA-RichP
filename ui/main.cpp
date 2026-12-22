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
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QPixmap>
#include <QUrl>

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
        {"PAUSED",{"PAUSED","EN PAUSE","EN PAUSA","PAUSIERT","ПАУЗА","已暂停","一時停止"}},
        {"Reset to defaults",{"Reset to defaults","Réinitialiser par défaut","Restablecer valores","Auf Standard zurücksetzen","Сбросить настройки","恢复默认设置","既定値に戻す"}},
        {"Custom presence has been reset to the application defaults.",{"Custom presence has been reset to the application defaults.","La présence personnalisée a été réinitialisée aux valeurs par défaut de l’application.","La presencia personalizada se restableció a los valores predeterminados de la aplicación.","Die benutzerdefinierte Präsenz wurde auf die App-Standards zurückgesetzt.","Пользовательский статус сброшен к настройкам приложения по умолчанию.","自定义状态已恢复为应用默认设置。","カスタムプレゼンスをアプリの既定値に戻しました。"}},
        {"Details and State cannot be empty.",{"Details and State cannot be empty.","Les champs Détails et État ne peuvent pas être vides.","Los campos Detalles y Estado no pueden estar vacíos.","Details und Status dürfen nicht leer sein.","Поля подробностей и состояния не могут быть пустыми.","详情和状态不能为空。","詳細とステータスは空欄にできません。"}},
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
        {"GTA RP by Sam will start when you sign in to Windows.",{"GTA RP by Sam will start when you sign in to Windows.","GTA RP by Sam démarrera lorsque vous ouvrirez votre session Windows.","GTA RP by Sam se iniciará al iniciar sesión en Windows.","GTA RP by Sam wird beim Anmelden bei Windows gestartet.","GTA RP by Sam будет запускаться при входе в Windows.","登录 Windows 时将启动 GTA RP by Sam。","Windowsへのサインイン時にGTA RP by Samが起動します。"}},
        {"GTA RP by Sam will no longer start automatically with Windows.",{"GTA RP by Sam will no longer start automatically with Windows.","GTA RP by Sam ne démarrera plus automatiquement avec Windows.","GTA RP by Sam ya no se iniciará automáticamente con Windows.","GTA RP by Sam wird nicht mehr automatisch mit Windows gestartet.","GTA RP by Sam больше не будет запускаться вместе с Windows.","GTA RP by Sam 将不再随 Windows 自动启动。","GTA RP by SamはWindows起動時に自動実行されなくなります。"}},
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
        {"Recent background-service events and diagnostics.",{"Recent background-service events and diagnostics.","Événements récents et diagnostics du service en arrière-plan.","Eventos recientes y diagnósticos del servicio en segundo plano.","Aktuelle Ereignisse und Diagnosen des Hintergrunddienstes.","Последние события и диагностика фоновой службы.","后台服务的近期事件和诊断信息。","バックグラウンドサービスの最近のイベントと診断。"}}

    };
    const int index = qBound(0, language, 6);
    return words.contains(source) ? words.value(source).value(index, source) : source;
}
QString translatedNote(int language, const QString &source) {
    static const QHash<QString, QStringList> notes = {
        {"v0.5.0-beta.7  ·  Reset, validation and presence reliability", {"v0.5.0-beta.7  ·  Reset, validation and presence reliability", "v0.5.0-beta.7  ·  Réinitialisation, validation et fiabilité de la présence", "v0.5.0-beta.7  ·  Restablecimiento, validación y fiabilidad de presencia", "v0.5.0-beta.7  ·  Zurücksetzen, Validierung und Zuverlässigkeit der Präsenz", "v0.5.0-beta.7  ·  Сброс, проверка и надёжность статуса", "v0.5.0-beta.7  ·  重置、验证和状态可靠性", "v0.5.0-beta.7  ·  リセット、入力検証、プレゼンスの信頼性"}},
        {"Added a one-click reset for Custom Presence, stricter validation for required text and asset limits, a clear red PAUSED button state with a brief pause flash, and faster pause/resume handling. Pausing clears Discord Rich Presence and disconnects the IPC session; default presence, timestamps and updater behaviour remain part of the regression checks. Also corrected Stable and Beta release ordering so the newest versions appear first, and hid releases older than v0.4.5 because they do not include the in-app updater.", {"Added a one-click reset for Custom Presence, stricter validation for required text and asset limits, a clear red PAUSED button state with a brief pause flash, and faster pause/resume handling. Pausing clears Discord Rich Presence and disconnects the IPC session; default presence, timestamps and updater behaviour remain part of the regression checks. Stable and Beta release histories now show the newest supported versions first. Releases older than v0.4.5 are hidden because they do not include the in-app updater.", "Ajout d’une réinitialisation en un clic de la présence personnalisée, d’une validation plus stricte des champs obligatoires et des limites des ressources, d’un bouton PAUSED rouge avec un bref flash lors de la pause et d’une réaction plus rapide à la pause/reprise. La mise en pause efface la présence Discord et ferme la session IPC ; la présence par défaut, les horodatages et le programme de mise à jour restent couverts par les vérifications de régression. L’historique Stable et Beta affiche désormais les versions prises en charge les plus récentes en premier. Les versions antérieures à v0.4.5 sont masquées, car elles ne disposent pas du programme de mise à jour intégré.", "Se añadió un restablecimiento de la presencia personalizada con un clic, validación más estricta de los campos obligatorios y los límites de recursos, un botón PAUSED rojo con un breve destello al pausar y una respuesta más rápida al pausar/reanudar. Al pausar se elimina la presencia de Discord y se cierra la sesión IPC; la presencia predeterminada, las marcas de tiempo y el actualizador siguen incluidos en las comprobaciones de regresión. Los historiales Stable y Beta ahora muestran primero las versiones compatibles más recientes. Se ocultan las versiones anteriores a v0.4.5 porque no incluyen el actualizador integrado.", "Es wurden ein Ein-Klick-Reset für die benutzerdefinierte Präsenz, strengere Prüfungen für Pflichtfelder und Asset-Grenzen, ein roter PAUSED-Button mit kurzem Aufblitzen beim Pausieren sowie schnellere Pause-/Fortsetzen-Reaktionen ergänzt. Beim Pausieren wird die Discord-Präsenz entfernt und die IPC-Verbindung geschlossen; Standardpräsenz, Zeitstempel und Updater bleiben Teil der Regressionstests. Die Stable- und Beta-Versionsverläufe zeigen jetzt die neuesten unterstützten Versionen zuerst. Versionen vor v0.4.5 werden ausgeblendet, da sie keinen integrierten Updater enthalten.", "Добавлен сброс пользовательского статуса одним нажатием, более строгая проверка обязательных полей и ограничений ресурсов, красная кнопка PAUSED с короткой вспышкой при паузе и более быстрая реакция на паузу/возобновление. При паузе активность Discord очищается, а IPC-сеанс закрывается; стандартный статус, временные метки и обновление остаются частью регрессионных проверок. Теперь в истории Stable и Beta сначала отображаются самые новые поддерживаемые версии. Версии старше v0.4.5 скрыты, поскольку в них нет встроенного обновления.", "新增一键重置自定义状态、更严格的必填文本和资源长度验证、暂停时短暂闪烁并保持红色的 PAUSED 按钮，以及更快的暂停/恢复响应。暂停时会清除 Discord 状态并断开 IPC 会话；默认状态、时间戳和更新程序仍纳入回归检查。 Stable 和 Beta 版本历史现在会优先显示最新的受支持版本。低于 v0.4.5 的版本因不包含应用内更新程序而被隐藏。", "カスタムプレゼンスのワンクリックリセット、必須テキストとアセット長の厳格な検証、停止時に短く点滅して赤く表示される PAUSED ボタン、より高速な一時停止/再開処理を追加しました。一時停止するとDiscordプレゼンスを消去し、IPC接続を閉じます。既定のプレゼンス、タイムスタンプ、アップデーターも回帰確認の対象です。 Stable と Beta のバージョン履歴で、対応する最新バージョンが先に表示されるようになりました。アプリ内アップデーターが含まれない v0.4.5 未満のバージョンは非表示になります。"}},
        {"v0.5.0-beta.6hotfix1  ·  Update discovery and version history", {"v0.5.0-beta.6hotfix1  ·  Update discovery and version history", "v0.5.0-beta.6hotfix1  ·  Détection des mises à jour et historique des versions", "v0.5.0-beta.6hotfix1  ·  Detección de actualizaciones e historial de versiones", "v0.5.0-beta.6hotfix1  ·  Update-Erkennung und Versionsverlauf", "v0.5.0-beta.6hotfix1  ·  Поиск обновлений и история версий", "v0.5.0-beta.6hotfix1  ·  更新检查与版本历史", "v0.5.0-beta.6hotfix1  ·  更新確認とバージョン履歴"}},
        {"Fixed update checks and version history to sort releases by semantic version instead of GitHub's publication order. Beta.6 and its hotfixes are now correctly recognised as newer than Beta.5.", {"Fixed update checks and version history to sort releases by semantic version instead of GitHub's publication order. Beta.6 and its hotfixes are now correctly recognised as newer than Beta.5.", "Correction de la vérification des mises à jour et de l’historique : les versions sont désormais triées par numéro sémantique plutôt que par ordre de publication GitHub. Beta.6 et ses correctifs sont correctement reconnus comme plus récents que Beta.5.", "Se corrigieron la búsqueda de actualizaciones y el historial para ordenar las versiones por número semántico en lugar del orden de publicación de GitHub. Beta.6 y sus correcciones ahora se reconocen correctamente como más recientes que Beta.5.", "Update-Prüfung und Versionsverlauf sortieren Veröffentlichungen jetzt nach semantischer Versionsnummer statt nach der GitHub-Reihenfolge. Beta.6 und seine Hotfixes werden korrekt als neuer als Beta.5 erkannt.", "Исправлены проверка обновлений и история версий: выпуски теперь сортируются по номеру версии, а не по порядку публикации GitHub. Beta.6 и его исправления правильно распознаются как более новые, чем Beta.5.", "修复了更新检查和版本历史记录：现在按语义版本号排序，而不是依赖 GitHub 的发布时间顺序。Beta.6 及其热修复版本现在会正确识别为比 Beta.5 更新。", "更新確認とバージョン履歴を修正し、GitHubの公開順ではなくセマンティックバージョン順で並べ替えるようにしました。Beta.6とそのホットフィックスがBeta.5より新しいバージョンとして正しく認識されます。"}},
        {"v0.5.0-beta.6  ·  Custom Rich Presence images", {"v0.5.0-beta.6  ·  Custom Rich Presence images", "v0.5.0-beta.6  ·  Images de présence personnalisée", "v0.5.0-beta.6  ·  Imágenes de presencia personalizada", "v0.5.0-beta.6  ·  Benutzerdefinierte Rich-Presence-Bilder", "v0.5.0-beta.6  ·  Пользовательские изображения статуса", "v0.5.0-beta.6  ·  自定义 Rich Presence 图片", "v0.5.0-beta.6  ·  カスタムRich Presence画像"}},
        {"Added selectable main and optional small Discord images, custom hover text, a Discord asset picker, and a live preview that renders uploaded images. Image changes can be applied without restarting the app, and image settings are saved with presence profiles. Added seven-language localisation and asset parsing regression tests.", {"Added selectable main and optional small Discord images, custom hover text, a Discord asset picker, and a live preview that renders uploaded images. Image changes can be applied without restarting the app, and image settings are saved with presence profiles. Added seven-language localisation and asset parsing regression tests.", "Ajout d’une image Discord principale et d’une petite image facultative, de textes personnalisés au survol, d’un sélecteur d’assets Discord et d’un aperçu affichant les images importées. Les changements peuvent être appliqués sans redémarrer l’application et les paramètres sont enregistrés avec les profils. Ajout des traductions en sept langues et de tests de régression pour l’analyse des assets.", "Se añadieron una imagen principal de Discord y otra pequeña opcional, textos personalizados al pasar el cursor, un selector de recursos de Discord y una vista previa que muestra las imágenes cargadas. Los cambios se aplican sin reiniciar la aplicación y se guardan en los perfiles. Se añadieron traducciones a siete idiomas y pruebas de regresión para los recursos.", "Haupt- und optionale kleine Discord-Bilder, eigene Tooltip-Texte, eine Discord-Asset-Auswahl und eine Live-Vorschau mit den tatsächlich hochgeladenen Bildern wurden ergänzt. Bildänderungen lassen sich ohne Neustart übernehmen und werden in Präsenzprofilen gespeichert. Dazu kamen Übersetzungen in sieben Sprachen und Regressionstests für die Asset-Auswertung.", "Добавлены основное и дополнительное малое изображение Discord, собственные подсказки, выбор ресурсов Discord и предпросмотр загруженных изображений. Изменения применяются без перезапуска приложения, а параметры изображений сохраняются в профилях. Добавлены переводы на семь языков и регрессионные тесты обработки ресурсов.", "新增 Discord 主图和可选小图、自定义悬停提示、Discord 资源选择器，以及可显示已上传图片的实时预览。图片更改无需重启应用即可应用，并与状态配置文件一起保存。新增七种语言翻译和资源解析回归测试。", "Discordのメイン画像と任意の小画像、カスタムホバーテキスト、Discordアセット選択機能、アップロード済み画像を表示するライブプレビューを追加しました。画像の変更はアプリの再起動なしで適用でき、プレゼンスプロファイルに保存されます。7言語の翻訳とアセット解析の回帰テストも追加しました。"}},
        {"v0.5.0-beta.5  ·  Custom Presence, profiles and quality improvements", {"v0.5.0-beta.5  ·  Custom Presence, profiles and quality improvements", "v0.5.0-beta.5  ·  Présence personnalisée, profils et améliorations", "v0.5.0-beta.5  ·  Presencia personalizada, perfiles y mejoras", "v0.5.0-beta.5  ·  Benutzerdefinierte Präsenz, Profile und Verbesserungen", "v0.5.0-beta.5  ·  Настраиваемый статус, профили и улучшения", "v0.5.0-beta.5  ·  自定义状态、配置文件和改进", "v0.5.0-beta.5  ·  カスタムプレゼンス、プロファイル、品質改善"}},
        {"Added persistent Custom Details and State, named presence profiles, complete localisation for Custom Presence, collapsed Patch Notes, an improved version-history selector, faster startup and release checks, a dedicated Logs tab with expanded backend diagnostics, and UI refinements.", {"Added persistent Custom Details and State, named presence profiles, complete localisation for Custom Presence, collapsed Patch Notes, an improved version-history selector, faster startup and release checks, a dedicated Logs tab with expanded backend diagnostics, and UI refinements.", "Ajout des champs Détails et État persistants, de profils de présence nommés, de la localisation complète de la présence personnalisée, de notes de version repliées, d’un sélecteur d’historique amélioré, d’un démarrage et de vérifications de mises à jour plus rapides, d’un onglet Journaux avec diagnostics détaillés et d’améliorations de l’interface.", "Se añadieron Detalles y Estado persistentes, perfiles de presencia con nombre, localización completa de la presencia personalizada, notas de versión plegadas, un selector de historial mejorado, inicio y comprobaciones de actualizaciones más rápidos, una pestaña de registros con diagnósticos ampliados y mejoras de interfaz.", "Persistente Details- und Statusfelder, benannte Präsenzprofile, vollständige Lokalisierung der benutzerdefinierten Präsenz, eingeklappte Versionshinweise, eine verbesserte Versionsauswahl, schnellerer Start und schnellere Update-Prüfungen, ein eigener Protokoll-Tab mit erweiterten Backend-Diagnosen sowie UI-Verbesserungen wurden ergänzt.", "Добавлены постоянные поля подробностей и состояния, именованные профили статуса, полная локализация настраиваемого статуса, свёрнутые примечания к выпускам, улучшенный выбор истории версий, ускоренный запуск и проверка обновлений, отдельная вкладка журналов с расширенной диагностикой и улучшения интерфейса.", "新增可持久保存的详情和状态、命名状态配置文件、自定义状态完整本地化、默认折叠的更新日志、改进的版本历史选择器、更快的启动和更新检查、包含扩展后台诊断的独立日志页，以及界面优化。", "カスタム詳細とステータスの永続化、名前付きプレゼンスプロファイル、カスタムプレゼンスの完全な多言語化、折りたたみ式Patch Notes、改善されたバージョン履歴セレクター、起動と更新確認の高速化、詳細なバックエンド診断を表示するログタブ、UIの改善を追加しました。"}},
        {"v0.5.0-beta.4  ·  Custom Details and State (development)", {"v0.5.0-beta.4  ·  Custom Details and State (development)", "v0.5.0-beta.4  ·  Détails et état personnalisés (développement)", "v0.5.0-beta.4  ·  Detalles y estado personalizados (desarrollo)", "v0.5.0-beta.4  ·  Benutzerdefinierte Details und Status (Entwicklung)", "v0.5.0-beta.4  ·  Настраиваемые подробности и состояние (разработка)", "v0.5.0-beta.4  ·  自定义详情和状态（开发版）", "v0.5.0-beta.4  ·  カスタム詳細とステータス（開発版）"}},
        {"Made the Details and State fields functional. Custom text is sent to the Rust background service and applied to the live Discord Rich Presence without restarting the app. Each field supports up to 128 characters. Changes are session-only in this first implementation; saving profiles and persistence are planned for later Beta work.", {"Made the Details and State fields functional. Custom text is sent to the Rust background service and applied to the live Discord Rich Presence without restarting the app. Each field supports up to 128 characters. Changes are session-only in this first implementation; saving profiles and persistence are planned for later Beta work.", "Les champs Détails et État sont désormais fonctionnels. Le texte personnalisé est envoyé au service d’arrière-plan Rust et appliqué à la présence Discord sans redémarrer l’application. Chaque champ accepte jusqu’à 128 caractères. Dans cette première version, les modifications ne durent que pendant la session ; l’enregistrement des profils et la persistance sont prévus dans une prochaine version bêta.", "Los campos Detalles y Estado ya funcionan. El texto personalizado se envía al servicio en segundo plano de Rust y se aplica a la presencia de Discord sin reiniciar la aplicación. Cada campo admite hasta 128 caracteres. En esta primera versión, los cambios solo duran durante la sesión; el guardado de perfiles y la persistencia están previstos para futuras versiones beta.", "Die Felder Details und Status sind jetzt funktionsfähig. Benutzerdefinierter Text wird an den Rust-Hintergrunddienst gesendet und ohne Neustart der App auf die Discord-Präsenz angewendet. Jedes Feld unterstützt bis zu 128 Zeichen. In dieser ersten Implementierung gelten Änderungen nur für die Sitzung; das Speichern von Profilen und die dauerhafte Speicherung sind für spätere Beta-Versionen geplant.", "Поля «Подробности» и «Состояние» стали функциональными. Пользовательский текст отправляется фоновой службе Rust и применяется к активности Discord без перезапуска приложения. Каждое поле поддерживает до 128 символов. В первой реализации изменения действуют только в течение сеанса; сохранение профилей и постоянное хранение запланированы для следующих бета-версий.", "详情和状态输入框现已可用。自定义文本会发送到 Rust 后台服务，并在不重启应用的情况下应用到实时 Discord 状态。每个字段最多支持 128 个字符。此初始版本中的更改仅在当前会话期间有效；配置文件保存和持久化功能计划在后续 Beta 版本中推出。", "詳細とステータスの入力欄が機能するようになりました。カスタムテキストはRustバックグラウンドサービスに送信され、アプリを再起動せずにDiscordのプレゼンスへ反映されます。各フィールドは最大128文字です。この初期実装では変更はセッション中のみ有効で、プロファイルの保存と永続化は今後のベータ版で予定されています。"}},
        {"v0.5.0-beta.3  ·  Custom Presence UI foundations", {"v0.5.0-beta.3  ·  Custom Presence UI foundations", "v0.5.0-beta.3  ·  Bases de l’interface de présence personnalisée", "v0.5.0-beta.3  ·  Fundamentos de la interfaz de presencia personalizada", "v0.5.0-beta.3  ·  Grundlagen der Benutzeroberfläche für benutzerdefinierte Präsenz", "v0.5.0-beta.3  ·  Основа интерфейса настраиваемого статуса", "v0.5.0-beta.3  ·  自定义状态界面基础", "v0.5.0-beta.3  ·  カスタムプレゼンスUIの基盤"}},
        {"Added the Custom Presence page with visual placeholders for Details, State, large and small images, profiles and a live preview. Refreshed vertical and horizontal scrollbars. These controls were visual-only in Beta.3.", {"Added the Custom Presence page with visual placeholders for Details, State, large and small images, profiles and a live preview. Refreshed vertical and horizontal scrollbars. These controls were visual-only in Beta.3.", "Ajout d’une page Présence personnalisée avec des éléments visuels provisoires pour les détails, l’état, les grandes et petites images, les profils et un aperçu en direct. Les barres de défilement verticales et horizontales ont également été modernisées. Dans la bêta 3, ces commandes étaient uniquement visuelles.", "Se añadió la página Presencia personalizada con elementos visuales provisionales para Detalles, Estado, imágenes grandes y pequeñas, perfiles y una vista previa en directo. También se renovaron las barras de desplazamiento vertical y horizontal. En Beta 3, estos controles eran solo visuales.", "Die Seite für benutzerdefinierte Präsenz wurde mit visuellen Platzhaltern für Details, Status, große und kleine Bilder, Profile und eine Live-Vorschau ergänzt. Außerdem wurden vertikale und horizontale Bildlaufleisten überarbeitet. In Beta 3 waren diese Steuerelemente rein visuell.", "Добавлена страница настраиваемого статуса с визуальными заготовками для подробностей, состояния, больших и малых изображений, профилей и предпросмотра в реальном времени. Также обновлены вертикальные и горизонтальные полосы прокрутки. В Beta 3 эти элементы были только визуальными.", "新增自定义状态页面，为详情、状态、大图和小图、配置文件及实时预览提供了界面占位元素。同时改进了垂直和水平滚动条。在 Beta 3 中，这些控件仅用于展示界面。", "詳細、ステータス、大・小画像、プロファイル、ライブプレビューの表示用プレースホルダーを備えたカスタムプレゼンスページを追加しました。垂直・水平スクロールバーも刷新しました。Beta 3では、これらの操作項目は表示のみでした。"}},
        {"v0.5.0-beta.2  ·  Stable reliability fixes integrated into Beta", {"v0.5.0-beta.2  ·  Stable reliability fixes integrated into Beta", "v0.5.0-beta.2  ·  Intégration des correctifs de fiabilité Stable dans la bêta", "v0.5.0-beta.2  ·  Integración en Beta de las correcciones de fiabilidad de Stable", "v0.5.0-beta.2  ·  Übernahme der Stable-Zuverlässigkeitskorrekturen in Beta", "v0.5.0-beta.2  ·  Перенос исправлений стабильной версии в Beta", "v0.5.0-beta.2  ·  将 Stable 稳定性修复整合到 Beta", "v0.5.0-beta.2  ·  Stableの安定性修正をBetaに統合"}},
        {"Integrated the tested Stable v0.4.7 improvements into the Beta channel: reliable backend response handling, correct Stable/Beta release filtering, manual release channel validation, Beta-to-Stable downgrade support, and stronger settings and updater package protection.", {"Integrated the tested Stable v0.4.7 improvements into the Beta channel: reliable backend response handling, correct Stable/Beta release filtering, manual release channel validation, Beta-to-Stable downgrade support, and stronger settings and updater package protection.", "Intégration dans le canal bêta des améliorations testées de Stable v0.4.7 : gestion fiable des réponses du service, filtrage correct des versions Stable et Beta, validation manuelle du canal lors de l’installation, prise en charge du retour de Beta vers Stable et meilleure protection des paramètres et des paquets de mise à jour.", "Se integraron en el canal Beta las mejoras probadas de Stable v0.4.7: gestión fiable de las respuestas del servicio, filtrado correcto de versiones Stable y Beta, validación manual del canal de lanzamiento, compatibilidad con la vuelta de Beta a Stable y mayor protección de la configuración y los paquetes de actualización.", "Die getesteten Verbesserungen aus Stable v0.4.7 wurden in den Beta-Kanal übernommen: zuverlässige Verarbeitung von Backend-Antworten, korrekte Filterung von Stable- und Beta-Releases, manuelle Prüfung des Release-Kanals, Unterstützung für ein Downgrade von Beta auf Stable sowie besserer Schutz von Einstellungen und Updatepaketen.", "В канал Beta перенесены проверенные улучшения Stable v0.4.7: надёжная обработка ответов фоновой службы, корректная фильтрация выпусков Stable и Beta, ручная проверка канала установки, поддержка перехода с Beta на Stable и усиленная защита настроек и пакетов обновления.", "将经过测试的 Stable v0.4.7 改进整合到 Beta 通道：可靠处理后台服务响应、正确筛选 Stable/Beta 发行版、手动验证安装通道、支持从 Beta 降级到 Stable，并加强设置和更新包的保护。", "テスト済みのStable v0.4.7の改善をBetaチャンネルに統合しました。バックエンド応答の安定した処理、Stable/Betaリリースの正しいフィルタリング、手動インストール時のチャンネル検証、BetaからStableへのダウングレード対応、設定と更新パッケージの保護強化が含まれます。"}},
        {"v0.4.7  ·  Update reliability and channel fixes", {"v0.4.7  ·  Update reliability and channel fixes", "v0.4.7  ·  Fiabilité des mises à jour et correctifs des canaux", "v0.4.7  ·  Fiabilidad de las actualizaciones y correcciones de canales", "v0.4.7  ·  Zuverlässige Updates und Kanalfehlerbehebungen", "v0.4.7  ·  Надёжность обновлений и исправления каналов", "v0.4.7  ·  更新可靠性与通道修复", "v0.4.7  ·  アップデートの信頼性とチャンネル修正"}},
        {"Fixed version-history responses when data arrives in fragments. Improved Stable and Beta release filtering, enforced update-channel selection for manual installs, and enabled the Beta-to-Stable downgrade path. Added regression coverage confirming that user settings are preserved during full updates and downgrades.", {"Fixed version-history responses when data arrives in fragments. Improved Stable and Beta release filtering, enforced update-channel selection for manual installs, and enabled the Beta-to-Stable downgrade path. Added regression coverage confirming that user settings are preserved during full updates and downgrades.", "Correction des réponses de l’historique des versions lorsque les données arrivent par fragments. Amélioration du filtrage des versions Stable et Beta, vérification obligatoire du canal lors des installations manuelles et activation du retour de Beta vers Stable. Ajout de tests de régression confirmant la conservation des paramètres utilisateur lors des mises à jour complètes et des rétrogradations.", "Se corrigieron las respuestas del historial de versiones cuando los datos llegan en fragmentos. Se mejoró el filtrado de versiones Stable y Beta, se hizo obligatoria la selección del canal para instalaciones manuales y se habilitó la vuelta de Beta a Stable. Se añadieron pruebas de regresión para confirmar que la configuración del usuario se conserva durante las actualizaciones completas y las degradaciones.", "Fehler bei Versionsverläufen mit fragmentiert eintreffenden Daten behoben. Die Filterung von Stable- und Beta-Releases wurde verbessert, bei manuellen Installationen wird die Auswahl des Update-Kanals erzwungen und ein Downgrade von Beta auf Stable ermöglicht. Regressionstests bestätigen, dass Benutzereinstellungen bei vollständigen Updates und Downgrades erhalten bleiben.", "Исправлена обработка истории версий при поступлении данных фрагментами. Улучшена фильтрация выпусков Stable и Beta, для ручной установки теперь обязательно выбирается канал обновления, добавлена возможность перехода с Beta на Stable. Регрессионные тесты подтверждают сохранение пользовательских настроек при полном обновлении и откате.", "修复了版本历史数据分段到达时的响应问题。改进 Stable 和 Beta 发行版筛选，手动安装时强制选择更新通道，并支持从 Beta 降级到 Stable。新增回归测试，确认完整更新和降级过程中会保留用户设置。", "データが分割して届く場合のバージョン履歴応答を修正しました。Stable/Betaリリースのフィルタリングを改善し、手動インストール時の更新チャンネル選択を必須にし、BetaからStableへのダウングレードを可能にしました。完全更新とダウングレード時にユーザー設定が保持されることを確認する回帰テストも追加しました。"}},
        {"v0.4.6-hotfix1  ·  In-app release notes", {"v0.4.6-hotfix1  ·  In-app release notes", "v0.4.6-hotfix1  ·  Notes de version intégrées à l’application", "v0.4.6-hotfix1  ·  Notas de versión dentro de la aplicación", "v0.4.6-hotfix1  ·  Versionshinweise in der App", "v0.4.6-hotfix1  ·  Примечания к выпускам в приложении", "v0.4.6-hotfix1  ·  应用内发行说明", "v0.4.6-hotfix1  ·  アプリ内リリースノート"}},
        {"Added the missing v0.4.5 and v0.4.6 release history to the Patch Notes page. The application version shown in the sidebar is now generated from the package version so it stays accurate on future releases.", {"Added the missing v0.4.5 and v0.4.6 release history to the Patch Notes page. The application version shown in the sidebar is now generated from the package version so it stays accurate on future releases.", "Ajout de l’historique manquant des versions v0.4.5 et v0.4.6 à la page des notes de version. La version affichée dans la barre latérale est désormais générée à partir de la version du paquet afin de rester exacte lors des prochaines sorties.", "Se añadió al apartado de notas de versión el historial que faltaba de v0.4.5 y v0.4.6. La versión que aparece en la barra lateral ahora se obtiene de la versión del paquete para mantenerse actualizada en futuros lanzamientos.", "Der fehlende Versionsverlauf für v0.4.5 und v0.4.6 wurde zu den Patch Notes hinzugefügt. Die in der Seitenleiste angezeigte App-Version wird nun aus der Paketversion übernommen und bleibt dadurch bei zukünftigen Releases korrekt.", "В раздел примечаний добавлена отсутствовавшая история выпусков v0.4.5 и v0.4.6. Версия приложения в боковой панели теперь берётся из версии пакета, поэтому будет автоматически актуальной в будущих выпусках.", "在更新日志页面补充了缺失的 v0.4.5 和 v0.4.6 发行历史。侧边栏显示的应用版本现在由软件包版本自动生成，确保后续发行时保持准确。", "Patch Notesページに不足していたv0.4.5およびv0.4.6のリリース履歴を追加しました。サイドバーに表示されるアプリのバージョンはパッケージのバージョンから生成されるようになり、今後のリリースでも正確に表示されます。"}},
        {"v0.4.6  ·  Windows icon persistence", {"v0.4.6  ·  Windows icon persistence", "v0.4.6  ·  Conservation de l’icône Windows", "v0.4.6  ·  Persistencia del icono de Windows", "v0.4.6  ·  Beibehaltung des Windows-Symbols", "v0.4.6  ·  Сохранение значка Windows", "v0.4.6  ·  Windows 图标持久化", "v0.4.6  ·  Windowsアイコンの保持"}},
        {"Fixed the Windows application icon disappearing after an in-app update by embedding the icon into the Qt executable. The updater now rejects incomplete packages that do not contain icon.ico, preserves user settings, and includes regression tests for icon handling.", {"Fixed the Windows application icon disappearing after an in-app update by embedding the icon into the Qt executable. The updater now rejects incomplete packages that do not contain icon.ico, preserves user settings, and includes regression tests for icon handling.", "Correction de la disparition de l’icône Windows après une mise à jour intégrée en incorporant l’icône dans l’exécutable Qt. Le programme de mise à jour rejette désormais les paquets incomplets ne contenant pas icon.ico, conserve les paramètres utilisateur et inclut des tests de régression pour la gestion de l’icône.", "Se corrigió la desaparición del icono de Windows después de una actualización desde la aplicación al integrar el icono en el ejecutable Qt. El actualizador ahora rechaza paquetes incompletos que no incluyan icon.ico, conserva la configuración del usuario e incorpora pruebas de regresión para la gestión del icono.", "Das Verschwinden des Windows-App-Symbols nach einem In-App-Update wurde behoben, indem das Symbol in die Qt-Executable eingebettet wurde. Der Updater lehnt nun unvollständige Pakete ohne icon.ico ab, bewahrt Benutzereinstellungen und enthält Regressionstests für die Symbolverarbeitung.", "Исправлено исчезновение значка Windows после обновления из приложения: значок теперь встроен в исполняемый файл Qt. Обновлятор отклоняет неполные пакеты без icon.ico, сохраняет пользовательские настройки и включает регрессионные тесты обработки значка.", "通过将图标嵌入 Qt 可执行文件，修复了应用内更新后 Windows 应用图标消失的问题。更新程序现在会拒绝缺少 icon.ico 的不完整软件包，保留用户设置，并加入图标处理的回归测试。", "Qt実行ファイルにアイコンを埋め込むことで、アプリ内更新後にWindowsアプリのアイコンが消える問題を修正しました。アップデーターはicon.icoを含まない不完全なパッケージを拒否し、ユーザー設定を保持します。アイコン処理の回帰テストも追加しました。"}},
        {"v0.4.5  ·  First integration of the Beta channel", {"v0.4.5  ·  First integration of the Beta channel", "v0.4.5  ·  Première intégration du canal bêta", "v0.4.5  ·  Primera integración del canal Beta", "v0.4.5  ·  Erste Integration des Beta-Kanals", "v0.4.5  ·  Первое внедрение канала Beta", "v0.4.5  ·  首次整合 Beta 通道", "v0.4.5  ·  Betaチャンネルの初回統合"}},
        {"Introduced the Stable and Beta update channels, release history with manual rollback to older versions, SHA-256 verification for downloads, and independent discovery of Stable and Beta releases. Stable remains the default channel and production builds do not display Beta branding.", {"Introduced the Stable and Beta update channels, release history with manual rollback to older versions, SHA-256 verification for downloads, and independent discovery of Stable and Beta releases. Stable remains the default channel and production builds do not display Beta branding.", "Introduction des canaux de mise à jour Stable et Beta, de l’historique des versions avec retour manuel aux versions précédentes, de la vérification SHA-256 des téléchargements et de la recherche indépendante des versions Stable et Beta. Stable reste le canal par défaut et les versions de production n’affichent pas la marque Beta.", "Se introdujeron los canales de actualización Stable y Beta, el historial de versiones con reversión manual a versiones anteriores, la verificación SHA-256 de las descargas y la búsqueda independiente de versiones Stable y Beta. Stable sigue siendo el canal predeterminado y las compilaciones de producción no muestran la marca Beta.", "Die Update-Kanäle Stable und Beta, ein Versionsverlauf mit manuellem Rollback auf ältere Versionen, SHA-256-Prüfung von Downloads und die getrennte Suche nach Stable- und Beta-Releases wurden eingeführt. Stable bleibt der Standardkanal; Produktionsversionen zeigen kein Beta-Branding.", "Добавлены каналы обновления Stable и Beta, история выпусков с ручным откатом к старым версиям, проверка загрузок по SHA-256 и независимый поиск выпусков Stable и Beta. Stable остаётся каналом по умолчанию, а производственные сборки не используют оформление Beta.", "引入 Stable 和 Beta 更新通道、支持手动回退到旧版本的发行历史、下载文件的 SHA-256 校验，以及 Stable/Beta 发行版的独立检索。Stable 仍是默认通道，正式构建不会显示 Beta 品牌标识。", "Stable/Betaの更新チャンネル、旧バージョンへの手動ロールバックに対応したリリース履歴、ダウンロードのSHA-256検証、StableとBetaの独立したリリース検索を導入しました。Stableは引き続き既定のチャンネルで、正式ビルドにはBetaのブランド表示はありません。"}},
        {"v0.4.4  ·  Update and startup fixes", {"v0.4.4  ·  Update and startup fixes", "v0.4.4  ·  Correctifs des mises à jour et du démarrage", "v0.4.4  ·  Correcciones de actualización e inicio", "v0.4.4  ·  Fehlerbehebungen für Updates und Start", "v0.4.4  ·  Исправления обновлений и запуска", "v0.4.4  ·  更新与启动修复", "v0.4.4  ·  アップデートと起動の修正"}},
        {"Update checks compare the newest stable release against the exact installed app version and do not offer an update when you are already up to date. Windows startup is managed directly through the current-user registry, with clearer success and failure handling.", {"Update checks compare the newest stable release against the exact installed app version and do not offer an update when you are already up to date. Windows startup is managed directly through the current-user registry, with clearer success and failure handling.", "Les vérifications comparent la dernière version Stable à la version exacte installée et ne proposent aucune mise à jour lorsque l’application est déjà à jour. Le démarrage avec Windows est géré directement via le registre de l’utilisateur actuel, avec une gestion plus claire des réussites et des erreurs.", "Las comprobaciones comparan la versión Stable más reciente con la versión exacta instalada y no ofrecen actualizaciones si la aplicación ya está al día. El inicio con Windows se gestiona directamente mediante el registro del usuario actual, con una gestión más clara de los resultados y errores.", "Update-Prüfungen vergleichen das neueste Stable-Release mit der exakt installierten App-Version und bieten kein Update an, wenn die App bereits aktuell ist. Der Windows-Start wird direkt über die Registrierung des aktuellen Benutzers verwaltet, mit klarerer Erfolgs- und Fehlerbehandlung.", "Проверка обновлений сравнивает последнюю стабильную версию с точной установленной версией приложения и не предлагает обновление, если приложение уже актуально. Запуск вместе с Windows управляется напрямую через реестр текущего пользователя; обработка успехов и ошибок стала понятнее.", "更新检查会将最新 Stable 发行版与当前安装的精确应用版本进行比较；如果已是最新版本，则不会提示更新。Windows 启动项现在直接通过当前用户注册表管理，并改进了成功和失败时的反馈。", "更新チェックでは最新のStableリリースとインストール済みアプリの正確なバージョンを比較し、最新の場合は更新を提案しません。Windows起動設定は現在のユーザーのレジストリから直接管理され、成功・失敗時の処理も明確になりました。"}},
        {"v0.4.3-hotfix1  ·  Startup and updater fixes", {"v0.4.3-hotfix1  ·  Startup and updater fixes", "v0.4.3-hotfix1  ·  Correctifs du démarrage et du programme de mise à jour", "v0.4.3-hotfix1  ·  Correcciones del inicio y del actualizador", "v0.4.3-hotfix1  ·  Fehlerbehebungen für Start und Updater", "v0.4.3-hotfix1  ·  Исправления запуска и обновлятора", "v0.4.3-hotfix1  ·  启动与更新程序修复", "v0.4.3-hotfix1  ·  起動とアップデーターの修正"}},
        {"Fixed updater helper staging so repeated update attempts use a fresh temporary location. Improved Windows startup registration, surfaced actionable error details, and restored the checkbox when Windows rejects the change.", {"Fixed updater helper staging so repeated update attempts use a fresh temporary location. Improved Windows startup registration, surfaced actionable error details, and restored the checkbox when Windows rejects the change.", "Correction de la préparation de l’assistant de mise à jour afin que chaque nouvelle tentative utilise un nouvel emplacement temporaire. Amélioration de l’enregistrement au démarrage de Windows, affichage de détails d’erreur exploitables et rétablissement de la case à cocher lorsque Windows refuse la modification.", "Se corrigió la preparación del auxiliar del actualizador para que cada intento de actualización utilice una ubicación temporal nueva. Se mejoró el registro de inicio de Windows, se muestran detalles de error útiles y se restaura la casilla cuando Windows rechaza el cambio.", "Die Bereitstellung des Update-Hilfsprogramms wurde korrigiert, sodass wiederholte Update-Versuche einen neuen temporären Speicherort verwenden. Die Windows-Startregistrierung wurde verbessert, aussagekräftige Fehlerdetails werden angezeigt und das Kontrollkästchen wird wiederhergestellt, wenn Windows die Änderung ablehnt.", "Исправлена подготовка вспомогательного компонента обновлятора: каждая повторная попытка теперь использует новое временное расположение. Улучшена регистрация запуска Windows, добавлены полезные сведения об ошибках и восстановление флажка, если Windows отклоняет изменение.", "修复了更新辅助程序的暂存流程，使每次重复更新尝试都使用新的临时目录。改进 Windows 启动注册，提供可操作的错误详情，并在 Windows 拒绝更改时恢复复选框状态。", "アップデーター補助プログラムの準備処理を修正し、更新を再試行するたびに新しい一時フォルダーを使用するようにしました。Windows起動登録を改善し、対処可能なエラー詳細を表示し、Windowsが変更を拒否した場合はチェックボックスの状態を元に戻します。"}},
        {"v0.4.3  ·  Interface polish", {"v0.4.3  ·  Interface polish", "v0.4.3  ·  Finitions de l’interface", "v0.4.3  ·  Pulido de la interfaz", "v0.4.3  ·  Feinschliff der Oberfläche", "v0.4.3  ·  Улучшение интерфейса", "v0.4.3  ·  界面优化", "v0.4.3  ·  インターフェースの仕上げ"}},
        {"Polished the dashboard and overall Qt interface styling. Removed unwanted widget background bars, rebuilt Patch Notes as a scrollable view, added clear red (waiting) and blue (detected) game-status badges, and simplified the Discord Presence preview.", {"Polished the dashboard and overall Qt interface styling. Removed unwanted widget background bars, rebuilt Patch Notes as a scrollable view, added clear red (waiting) and blue (detected) game-status badges, and simplified the Discord Presence preview.", "Amélioration du tableau de bord et du style général de l’interface Qt. Suppression des bandes d’arrière-plan indésirables, reconstruction des notes de version sous forme de vue défilante, ajout d’indicateurs d’état du jeu rouges (en attente) et bleus (détecté), et simplification de l’aperçu de présence Discord.", "Se perfeccionó el panel y el estilo general de la interfaz Qt. Se eliminaron las franjas de fondo no deseadas, se reconstruyeron las notas de versión como una vista desplazable, se añadieron indicadores claros del estado del juego en rojo (en espera) y azul (detectado), y se simplificó la vista previa de presencia de Discord.", "Dashboard und allgemeines Qt-Oberflächendesign wurden verfeinert. Unerwünschte Widget-Hintergrundstreifen wurden entfernt, Patch Notes als scrollbare Ansicht neu aufgebaut, klare rote (wartend) und blaue (erkannt) Spielstatusanzeigen ergänzt und die Discord-Präsenzvorschau vereinfacht.", "Улучшены панель управления и общий стиль интерфейса Qt. Удалены нежелательные фоновые полосы виджетов, примечания к выпускам перестроены в прокручиваемое представление, добавлены понятные красные (ожидание) и синие (обнаружено) индикаторы состояния игры, упрощён предпросмотр статуса Discord.", "优化了仪表板和整体 Qt 界面样式。移除了多余的控件背景条，将更新日志改为可滚动视图，新增清晰的游戏状态标识（红色表示等待、蓝色表示已检测），并简化 Discord 状态预览。", "ダッシュボードとQtインターフェース全体のスタイルを改善しました。不要なウィジェット背景バーを削除し、Patch Notesをスクロール表示に再構築。ゲーム状態を示す赤（待機）と青（検出）のバッジを追加し、Discordプレゼンスのプレビューを簡素化しました。"}},
        {"v0.4.2  ·  Official release", {"v0.4.2  ·  Official release", "v0.4.2  ·  Version officielle", "v0.4.2  ·  Lanzamiento oficial", "v0.4.2  ·  Offizielle Veröffentlichung", "v0.4.2  ·  Официальный выпуск", "v0.4.2  ·  正式发行", "v0.4.2  ·  正式リリース"}},
        {"Complete Qt 6 interface redesign. Live VODKA process detection and Discord Rich Presence status, pause/resume controls, seven saved languages, Windows startup, system tray support, and integrated OTA updates. The portable updater replaces the full application package, preserves your settings, and includes rollback protection. Windows GUI mode prevents an unwanted console window.", {"Complete Qt 6 interface redesign. Live VODKA process detection and Discord Rich Presence status, pause/resume controls, seven saved languages, Windows startup, system tray support, and integrated OTA updates. The portable updater replaces the full application package, preserves your settings, and includes rollback protection. Windows GUI mode prevents an unwanted console window.", "Refonte complète de l’interface Qt 6. Détection en direct du processus VODKA et de l’état de présence Discord, commandes de pause/reprise, sept langues enregistrées, démarrage avec Windows, prise en charge de la zone de notification et mises à jour OTA intégrées. Le programme de mise à jour portable remplace le paquet complet de l’application, conserve vos paramètres et inclut une protection contre les retours en arrière. Le mode interface graphique Windows évite l’ouverture d’une fenêtre de console indésirable.", "Rediseño completo de la interfaz Qt 6. Detección en directo del proceso VODKA y del estado de presencia de Discord, controles para pausar y reanudar, siete idiomas guardados, inicio con Windows, compatibilidad con la bandeja del sistema y actualizaciones OTA integradas. El actualizador portátil sustituye el paquete completo de la aplicación, conserva la configuración e incluye protección contra retrocesos. El modo GUI de Windows evita que aparezca una ventana de consola no deseada.", "Vollständige Neugestaltung der Qt-6-Oberfläche. Live-Erkennung des VODKA-Prozesses und des Discord-Präsenzstatus, Pause-/Fortsetzen-Steuerung, sieben gespeicherte Sprachen, Windows-Start, System-Tray-Unterstützung und integrierte OTA-Updates. Der portable Updater ersetzt das gesamte Anwendungspaket, bewahrt Einstellungen und bietet Rollback-Schutz. Der Windows-GUI-Modus verhindert ein unerwünschtes Konsolenfenster.", "Полностью переработан интерфейс Qt 6. Добавлены обнаружение процесса VODKA в реальном времени и отображение статуса Discord Rich Presence, управление паузой и возобновлением, семь сохраняемых языков, запуск вместе с Windows, поддержка системного трея и встроенные OTA-обновления. Портативный обновлятор заменяет полный пакет приложения, сохраняет настройки и защищает от отката. Режим Windows GUI предотвращает появление нежелательного окна консоли.", "全面重新设计 Qt 6 界面。新增 VODKA 进程实时检测和 Discord Rich Presence 状态显示、暂停/恢复控件、七种可保存语言、Windows 启动、系统托盘支持及内置 OTA 更新。便携式更新程序会替换完整应用软件包、保留用户设置并提供回滚保护。Windows GUI 模式可避免出现不需要的控制台窗口。", "Qt 6インターフェースを全面的に再設計しました。VODKAプロセスとDiscord Rich Presence状態のリアルタイム検出、一時停止・再開操作、7言語の保存、Windows起動、システムトレイ対応、OTAアップデートを統合。ポータブルアップデーターはアプリ全体を置き換え、設定を保持し、ロールバック保護を備えています。Windows GUIモードにより不要なコンソールウィンドウが表示されません。"}},
        {"v0.4.1  ·  Presence layout", {"v0.4.1  ·  Presence layout", "v0.4.1  ·  Mise en page de la présence", "v0.4.1  ·  Diseño de presencia", "v0.4.1  ·  Layout der Präsenz", "v0.4.1  ·  Макет статуса", "v0.4.1  ·  状态布局", "v0.4.1  ·  プレゼンスのレイアウト"}},
        {"Improved Presence panel spacing so the Leonida state and status badge fit comfortably inside the card.", {"Improved Presence panel spacing so the Leonida state and status badge fit comfortably inside the card.", "Amélioration de l’espacement du panneau Présence afin que l’état de Leonida et l’indicateur de statut tiennent confortablement dans la carte.", "Se mejoró el espaciado del panel Presencia para que el estado de Leonida y la insignia de estado encajen cómodamente en la tarjeta.", "Die Abstände im Präsenzbereich wurden verbessert, damit der Leonida-Status und die Statusanzeige bequem in die Karte passen.", "Улучшены отступы панели статуса, чтобы состояние Leonida и индикатор статуса удобно размещались внутри карточки.", "调整了状态面板的间距，使 Leonida 状态和状态标记能够舒适地显示在卡片内。", "プレゼンスパネルの余白を調整し、Leonidaの状態とステータスバッジがカード内にゆとりを持って収まるようにしました。"}},
        {"v0.4.0  ·  In-app updates", {"v0.4.0  ·  In-app updates", "v0.4.0  ·  Mises à jour intégrées à l’application", "v0.4.0  ·  Actualizaciones desde la aplicación", "v0.4.0  ·  In-App-Updates", "v0.4.0  ·  Обновления внутри приложения", "v0.4.0  ·  应用内更新", "v0.4.0  ·  アプリ内アップデート"}},
        {"Added GitHub update checks, verified downloads, in-place installation and rollback handling.", {"Added GitHub update checks, verified downloads, in-place installation and rollback handling.", "Ajout de la vérification des mises à jour GitHub, des téléchargements vérifiés, de l’installation sur place et de la gestion des retours arrière.", "Se añadieron comprobaciones de actualizaciones de GitHub, descargas verificadas, instalación en el mismo directorio y gestión de retrocesos.", "GitHub-Update-Prüfungen, verifizierte Downloads, Installation am bestehenden Speicherort und Rollback-Verarbeitung wurden hinzugefügt.", "Добавлены проверки обновлений GitHub, проверка загружаемых файлов, установка поверх текущей версии и обработка отката.", "新增 GitHub 更新检查、下载验证、原位安装和回滚处理。", "GitHubの更新チェック、検証済みダウンロード、上書きインストール、ロールバック処理を追加しました。"}},
        {"v0.3.5  ·  Patch notes", {"v0.3.5  ·  Patch notes", "v0.3.5  ·  Notes de version", "v0.3.5  ·  Notas de versión", "v0.3.5  ·  Versionshinweise", "v0.3.5  ·  Примечания к выпускам", "v0.3.5  ·  更新日志", "v0.3.5  ·  パッチノート"}},
        {"Redesigned release notes with clearer cards, improved readability and translated history.", {"Redesigned release notes with clearer cards, improved readability and translated history.", "Refonte des notes de version avec des cartes plus claires, une meilleure lisibilité et un historique traduit.", "Se rediseñaron las notas de versión con tarjetas más claras, mejor legibilidad e historial traducido.", "Die Versionshinweise wurden mit übersichtlicheren Karten, besserer Lesbarkeit und übersetztem Verlauf neu gestaltet.", "Обновлён раздел примечаний: более понятные карточки, улучшенная читаемость и переведённая история выпусков.", "重新设计发行说明，采用更清晰的卡片布局、提升可读性，并翻译历史记录。", "リリースノートを再設計し、カードを見やすくし、可読性を向上させ、履歴を翻訳しました。"}},
        {"v0.3.4  ·  Multilingual support", {"v0.3.4  ·  Multilingual support", "v0.3.4  ·  Prise en charge multilingue", "v0.3.4  ·  Compatibilidad multilingüe", "v0.3.4  ·  Mehrsprachige Unterstützung", "v0.3.4  ·  Поддержка нескольких языков", "v0.3.4  ·  多语言支持", "v0.3.4  ·  多言語対応"}},
        {"Added seven languages with instant switching and saved preferences.", {"Added seven languages with instant switching and saved preferences.", "Ajout de sept langues avec changement instantané et préférences enregistrées.", "Se añadieron siete idiomas con cambio instantáneo y preferencias guardadas.", "Sieben Sprachen mit sofortigem Wechsel und gespeicherten Einstellungen wurden hinzugefügt.", "Добавлены семь языков с мгновенным переключением и сохранением настроек.", "新增七种语言，支持即时切换并保存语言偏好。", "7言語を追加し、即時切り替えと設定の保存に対応しました。"}},
        {"v0.3.3  ·  Startup and tray", {"v0.3.3  ·  Startup and tray", "v0.3.3  ·  Démarrage et zone de notification", "v0.3.3  ·  Inicio y bandeja del sistema", "v0.3.3  ·  Autostart und Infobereich", "v0.3.3  ·  Запуск и системный трей", "v0.3.3  ·  启动与系统托盘", "v0.3.3  ·  起動とシステムトレイ"}},
        {"Added Windows startup option and system tray behaviour.", {"Added Windows startup option and system tray behaviour.", "Ajout de l’option de démarrage avec Windows et du comportement dans la zone de notification.", "Se añadió la opción de inicio con Windows y el comportamiento de la bandeja del sistema.", "Die Windows-Autostartoption und das Verhalten im Infobereich wurden hinzugefügt.", "Добавлены запуск вместе с Windows и работа в системном трее.", "新增 Windows 启动选项和系统托盘行为。", "Windows起動オプションとシステムトレイ機能を追加しました。"}},
        {"v0.3.1  ·  Interface redesign", {"v0.3.1  ·  Interface redesign", "v0.3.1  ·  Refonte de l’interface", "v0.3.1  ·  Rediseño de la interfaz", "v0.3.1  ·  Neugestaltung der Oberfläche", "v0.3.1  ·  Переработка интерфейса", "v0.3.1  ·  界面重新设计", "v0.3.1  ·  インターフェースの再設計"}},
        {"Cleaner VODKA-inspired interface and custom navigation.", {"Cleaner VODKA-inspired interface and custom navigation.", "Interface inspirée de VODKA plus épurée et navigation personnalisée.", "Interfaz más limpia inspirada en VODKA y navegación personalizada.", "Übersichtlichere, von VODKA inspirierte Oberfläche und benutzerdefinierte Navigation.", "Более чистый интерфейс в стиле VODKA и настраиваемая навигация.", "采用更简洁的 VODKA 风格界面和自定义导航。", "VODKAに着想を得た、よりすっきりしたインターフェースとカスタムナビゲーション。"}},
        {"v0.3.0  ·  Standalone GUI", {"v0.3.0  ·  Standalone GUI", "v0.3.0  ·  Interface graphique autonome", "v0.3.0  ·  Interfaz gráfica independiente", "v0.3.0  ·  Eigenständige grafische Oberfläche", "v0.3.0  ·  Автономный графический интерфейс", "v0.3.0  ·  独立图形界面", "v0.3.0  ·  スタンドアロンGUI"}},
        {"New branding, standalone graphical interface and automatic VODKA process detection.", {"New branding, standalone graphical interface and automatic VODKA process detection.", "Nouvelle identité visuelle, interface graphique autonome et détection automatique du processus VODKA.", "Nueva identidad visual, interfaz gráfica independiente y detección automática del proceso VODKA.", "Neues Branding, eigenständige grafische Oberfläche und automatische Erkennung des VODKA-Prozesses.", "Новый фирменный стиль, автономный графический интерфейс и автоматическое обнаружение процесса VODKA.", "采用全新品牌设计、独立图形界面，并自动检测 VODKA 进程。", "新しいブランドデザイン、スタンドアロンのグラフィカルインターフェース、自動VODKAプロセス検出を追加しました。"}},
        {"v0.2  ·  First graphical interface", {"v0.2  ·  First graphical interface", "v0.2  ·  Première interface graphique", "v0.2  ·  Primera interfaz gráfica", "v0.2  ·  Erste grafische Oberfläche", "v0.2  ·  Первый графический интерфейс", "v0.2  ·  首个图形界面", "v0.2  ·  初のグラフィカルインターフェース"}},
        {"Introduced the Windows desktop interface.", {"Introduced the Windows desktop interface.", "Introduction de l’interface de bureau Windows.", "Se introdujo la interfaz de escritorio de Windows.", "Die Windows-Desktopoberfläche wurde eingeführt.", "Представлен интерфейс Windows для рабочего стола.", "首次推出 Windows 桌面界面。", "Windowsデスクトップインターフェースを導入しました。"}},
        {"v0.1  ·  Initial release", {"v0.1  ·  Initial release", "v0.1  ·  Version initiale", "v0.1  ·  Lanzamiento inicial", "v0.1  ·  Erstveröffentlichung", "v0.1  ·  Первый выпуск", "v0.1  ·  初始发行版", "v0.1  ·  初回リリース"}},
        {"First Discord Rich Presence implementation.", {"First Discord Rich Presence implementation.", "Première implémentation de Discord Rich Presence.", "Primera implementación de Discord Rich Presence.", "Erste Implementierung von Discord Rich Presence.", "Первая реализация Discord Rich Presence.", "首次实现 Discord Rich Presence。", "Discord Rich Presenceの初回実装。"}},
    };
    const int index = qBound(0, language, 6);
    return notes.contains(source) ? notes.value(source).value(index, source) : source;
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
            QMessageBox::critical(this,"GTA RP by Sam",text("The backend file gta-rp-backend.exe is missing."));
            return false;
        }
        backendStarted = QProcess::startDetached(backend,{"--backend-service"},QCoreApplication::applicationDirPath());
        if (!backendStarted) return false;
        for (int i=0;i<30;i++) {
            QThread::msleep(100);
            if (request("get_state").value("ok").toBool()) return true;
        }
        QMessageBox::critical(this,"GTA RP by Sam",text("The background service could not be started."));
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
        if (presenceToggle) {
            presenceToggle->setText(enabled ? text("Pause presence") : text("PAUSED"));
            presenceToggle->setStyleSheet(enabled ? QString() :
                "QPushButton{background:#7F2632;color:#FFFFFF;border:1px solid #E05B68;border-radius:8px;padding:10px 15px;font-size:11px;font-weight:800;letter-spacing:1px;} QPushButton:hover{background:#96313E;border-color:#FF8795;}");
        }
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
        connect(presenceToggle,&QPushButton::clicked,this,[this]{
            const bool wasEnabled=request("get_state").value("data").toObject().value("presence_enabled").toBool(true);
            auto r=request("toggle_presence");
            if(!r.value("ok").toBool()){QMessageBox::warning(this,"GTA RP by Sam",r.value("error").toString());return;}
            if(wasEnabled) {
                presenceToggle->setStyleSheet("QPushButton{background:#E34B5B;color:#FFFFFF;border:1px solid #FF9AA5;border-radius:8px;padding:10px 15px;font-size:11px;font-weight:800;letter-spacing:1px;}");
                QTimer::singleShot(220,this,[this]{applyState();});
            } else applyState();
        });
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
        textLayout->addWidget(label(text("Main Discord image asset"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *largeImageKey=new QComboBox; largeImageKey->setEditable(true); largeImageKey->setInsertPolicy(QComboBox::NoInsert); largeImageKey->lineEdit()->setMaxLength(256); largeImageKey->setPlaceholderText(text("Select or enter an asset key")); textLayout->addWidget(largeImageKey);
        textLayout->addWidget(label(text("Choose an uploaded Discord asset or enter its key manually. Leave empty to use the default GTA VI image."),"font-size:11px;color:#8298A1;"));
        textLayout->addWidget(label(text("Small Discord image asset (optional)"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *smallImageKey=new QComboBox; smallImageKey->setEditable(true); smallImageKey->setInsertPolicy(QComboBox::NoInsert); smallImageKey->lineEdit()->setMaxLength(256); smallImageKey->setPlaceholderText(text("Select or enter a key; empty hides the image")); textLayout->addWidget(smallImageKey);
        textLayout->addWidget(label(text("Optional secondary image shown in the lower-right corner of your Discord activity."),"font-size:11px;color:#8298A1;"));
        auto *assetControls=new QHBoxLayout; auto *refreshAssets=action(text("Refresh Discord assets")); auto *assetStatus=label(text("Refresh to load images uploaded to your Discord application."),"font-size:11px;color:#8298A1;"); assetControls->addWidget(refreshAssets); assetControls->addWidget(assetStatus,1); textLayout->addLayout(assetControls);
        textLayout->addWidget(label(text("Main image hover text (optional)"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *largeImageText=new QLineEdit; largeImageText->setPlaceholderText(text("Default: Grand Theft Auto VI")); largeImageText->setMaxLength(128); textLayout->addWidget(largeImageText);
        textLayout->addWidget(label(text("Small image hover text (optional)"),"font-size:13px;font-weight:650;color:#F2F7F8;"));
        auto *smallImageText=new QLineEdit; smallImageText->setPlaceholderText(text("Default: Grand Theft Auto VI")); smallImageText->setMaxLength(128); textLayout->addWidget(smallImageText);
        textLayout->addWidget(label(text("These messages appear when someone hovers over each image in Discord. Leave either field empty to use the default game title."),"font-size:11px;color:#8298A1;"));
        const auto initial=request("get_state").value("data").toObject();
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
        textLayout->addLayout(presenceActions); textLayout->addWidget(presenceStatus);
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
        connect(refreshAssets,&QPushButton::clicked,this,[this,largeImageKey,smallImageKey,assetStatus,refreshAssets]{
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
        });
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
        layout->addWidget(profiles);
        auto *preview=card(); auto *previewLayout=new QVBoxLayout(preview);
        previewLayout->setContentsMargins(20,18,20,18); previewLayout->setSpacing(10);
        previewLayout->addWidget(label(text("LIVE PREVIEW"),"font-size:10px;font-weight:700;letter-spacing:1.5px;color:#8FA4AD;"));
        auto *discordCard=new QFrame; discordCard->setStyleSheet("QFrame{background:#1E252D;border:1px solid #303943;border-radius:10px;}");
        auto *discordLayout=new QHBoxLayout(discordCard); discordLayout->setContentsMargins(14,14,14,14); discordLayout->setSpacing(12);
        auto *imageColumn=new QVBoxLayout; imageColumn->setContentsMargins(0,0,0,0); imageColumn->setSpacing(5);
        auto *mainImage=new QFrame; mainImage->setFixedSize(88,88); mainImage->setStyleSheet("QFrame{background:#303B47;border:1px solid #526171;border-radius:9px;}");
        auto *mainImageLayout=new QVBoxLayout(mainImage); mainImageLayout->setContentsMargins(5,5,5,5);
        auto *mainImageLabel=label("gta6","font-size:10px;font-weight:700;color:#DCE5ED;"); mainImageLabel->setAlignment(Qt::AlignCenter); mainImageLabel->setWordWrap(true); mainImageLayout->addWidget(mainImageLabel);
        auto *smallImage=new QFrame; smallImage->setFixedSize(40,40); smallImage->setStyleSheet("QFrame{background:#465361;border:2px solid #1E252D;border-radius:20px;}");
        auto *smallImageLayout=new QVBoxLayout(smallImage); smallImageLayout->setContentsMargins(3,3,3,3);
        auto *smallImageLabel=label("","font-size:8px;font-weight:700;color:#FFFFFF;"); smallImageLabel->setAlignment(Qt::AlignCenter); smallImageLabel->setWordWrap(true); smallImageLayout->addWidget(smallImageLabel);
        imageColumn->addWidget(mainImage); imageColumn->addWidget(smallImage,0,Qt::AlignRight); discordLayout->addLayout(imageColumn);
        auto *activityColumn=new QVBoxLayout; activityColumn->setSpacing(5);
        activityColumn->addWidget(label(text("Grand Theft Auto VI"),"font-size:14px;font-weight:700;color:#F2F7F8;"));
        auto *previewDetails=label(details->text(),"font-size:12px;color:#E1E7EC;");
        auto *previewState=label(state->text(),"font-size:12px;color:#B5C0CA;");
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
        layout->addWidget(preview); layout->addStretch(); scroll->setWidget(content); root->addWidget(scroll,1);
        return page;
    }
    QWidget *makeSettings() {
        auto *page=new QWidget; auto *l=new QVBoxLayout(page); l->setContentsMargins(34,30,34,28); l->setSpacing(18);
        l->addWidget(label(text("SETTINGS  /  APPLICATION"),"color:#7F969F;font-size:10px;font-weight:700;letter-spacing:2px;"));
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
        channelRow->addWidget(label(text("Update channel"),"font-size:13px;font-weight:600;color:#F2F7F8;"));
        channelRow->addStretch(); channelCombo=new QComboBox; channelCombo->addItems({"Stable","Beta"});
        channelCombo->setFixedWidth(150); channelRow->addWidget(channelCombo); cl->addLayout(channelRow);
        connect(channelCombo,qOverload<int>(&QComboBox::currentIndexChanged),this,[this](int index){
            auto r=request("set_channel",QString(index==1 ? "beta" : "stable"));
            if(!r.value("ok").toBool()) QMessageBox::warning(this,text("Update channel"),r.value("error").toString());
            else QMessageBox::information(this,text("Update channel"),text(index==1 ? "Beta channel selected. Preview releases will be offered." : "Stable channel selected."));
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
                QMessageBox::critical(this, text(enabled ? "Could not enable Start with Windows" : "Could not disable Start with Windows"), text(error));
            } else {
                QMessageBox::information(this,"GTA RP by Sam",text(enabled ? "GTA RP by Sam will start when you sign in to Windows." : "GTA RP by Sam will no longer start automatically with Windows."));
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
            if(QMessageBox::question(this,text("Install selected version"),text("Install ")+tag+"? "+text("This may replace your current version. Your settings will be preserved."))!=QMessageBox::Yes)return;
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
            {"v0.5.0-beta.7  ·  Reset, validation and presence reliability","Added a one-click reset for Custom Presence, stricter validation for required text and asset limits, a clear red PAUSED button state with a brief pause flash, and faster pause/resume handling. Pausing clears Discord Rich Presence and disconnects the IPC session; default presence, timestamps and updater behaviour remain part of the regression checks. Also corrected Stable and Beta release ordering so the newest versions appear first, and hid releases older than v0.4.5 because they do not include the in-app updater."},
            {"v0.5.0-beta.6hotfix1  ·  Update discovery and version history","Fixed update checks and version history to sort releases by semantic version instead of GitHub's publication order. Beta.6 and its hotfixes are now correctly recognised as newer than Beta.5."},
            {"v0.5.0-beta.6  ·  Custom Rich Presence images","Added selectable main and optional small Discord images, custom hover text, a Discord asset picker, and a live preview that renders uploaded images. Image changes can be applied without restarting the app, and image settings are saved with presence profiles. Added seven-language localisation and asset parsing regression tests."},
            {"v0.5.0-beta.5  ·  Custom Presence, profiles and quality improvements","Added persistent Custom Details and State, named presence profiles, complete Custom Presence localisation, collapsed Patch Notes, an improved version-history selector, faster startup and release checks, a dedicated Logs tab with expanded backend diagnostics, and UI refinements."},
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
            const QString noteTitle = translatedNote(language, entry.first);
            const QString noteDescription = translatedNote(language, entry.second);
            auto *title=new QPushButton(QString::fromUtf8("▸  ")+noteTitle);
            title->setCheckable(true); title->setChecked(false); title->setStyleSheet("QPushButton{text-align:left;background:transparent;border:0;padding:2px;color:#35D6C5;font-size:13px;font-weight:700;} QPushButton:hover{color:#7BEBDD;}");
            auto *description=label(noteDescription,"font-size:12px;color:#A9BBC1;line-height:1.35;");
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
