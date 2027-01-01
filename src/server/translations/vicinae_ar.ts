<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ar">
<context>
    <name>AI::AcpProvider</name>
    <message>
        <location filename="../src/services/ai/acp/acp-provider.cpp" line="+605"/>
        <source>Not installed</source>
        <translation>غير مثبّت</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Requires Node.js</source>
        <translation>يتطلب Node.js</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Not signed in. Run &quot;%1&quot; in a terminal to sign in.</source>
        <translation>لم يتم تسجيل الدخول. شغّل &quot;%1&quot; في الطرفية لتسجيل الدخول.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Not signed in. Sign in to the agent from a terminal.</source>
        <translation>لم يتم تسجيل الدخول. سجّل الدخول إلى الوكيل من الطرفية.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Starting %1…</source>
        <translation>جارٍ بدء %1…</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+98"/>
        <source>Could not start %1.</source>
        <translation>تعذّر بدء %1.</translation>
    </message>
    <message>
        <location line="-74"/>
        <location line="+9"/>
        <source>No command is set.</source>
        <translation>لم يتم تعيين أي أمر.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Could not find %1.</source>
        <translation>تعذّر العثور على %1.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Requires Node.js to run %1, or %2 to be installed.</source>
        <translation>يتطلب Node.js لتشغيل %1، أو تثبيت %2.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is not installed, or could not be found.</source>
        <translation>%1 غير مثبّت أو تعذّر العثور عليه.</translation>
    </message>
    <message>
        <location line="+76"/>
        <source>Timed out waiting for %1 to respond.</source>
        <translation>انتهت مهلة انتظار استجابة %1.</translation>
    </message>
    <message>
        <location line="+247"/>
        <source>The agent was restarted, send your message again.</source>
        <translation>أُعيد تشغيل الوكيل، أرسل رسالتك مرة أخرى.</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>The selected reasoning level is no longer available. Choose another level and try again.</source>
        <translation>مستوى الاستدلال المحدد لم يعد متاحًا. اختر مستوى آخر وحاول مرة أخرى.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>The agent declined to respond.</source>
        <translation>رفض الوكيل الرد.</translation>
    </message>
</context>
<context>
    <name>AI::Agent</name>
    <message>
        <location filename="../src/services/ai/agentic-loop.cpp" line="+211"/>
        <source>The agent reached its step limit.</source>
        <translation>بلغ الوكيل الحد الأقصى لعدد الخطوات.</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>This model is not available right now.</source>
        <translation>هذا النموذج غير متاح حاليًا.</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Could not start the response.</source>
        <translation>تعذّر بدء الاستجابة.</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>The model returned an invalid tool call.</source>
        <translation>أعاد النموذج استدعاء أداة غير صالح.</translation>
    </message>
    <message>
        <location line="+139"/>
        <location line="+187"/>
        <source>Tool execution was cancelled.</source>
        <translation>أُلغي تنفيذ الأداة.</translation>
    </message>
    <message>
        <location line="-165"/>
        <location line="+60"/>
        <source>This tool is not enabled.</source>
        <translation>هذه الأداة غير مفعّلة.</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+17"/>
        <source>The user declined to run this tool.</source>
        <translation>رفض المستخدم تشغيل هذه الأداة.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>The tool did not return a result.</source>
        <translation>لم تُرجع الأداة أي نتيجة.</translation>
    </message>
</context>
<context>
    <name>AI::LocalProvider</name>
    <message>
        <location filename="../src/services/ai/local/local-provider.cpp" line="+22"/>
        <source>Vicinae-managed models, mostly for dictation purposes.</source>
        <translation>نماذج يديرها Vicinae، معظمها لأغراض الإملاء الصوتي.</translation>
    </message>
    <message>
        <location filename="../src/services/ai/local/local-provider.hpp" line="+26"/>
        <source>Built-in</source>
        <translation>مدمج</translation>
    </message>
</context>
<context>
    <name>AIChatCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="+30"/>
        <source>AI Chat</source>
        <translation>محادثة الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open your AI conversations in a dedicated window.</source>
        <translation>فتح محادثات الذكاء الاصطناعي في نافذة مخصصة.</translation>
    </message>
</context>
<context>
    <name>AIModelDeleteDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/AIModelDeleteDialog.qml" line="+28"/>
        <source>Delete %1?</source>
        <translation>حذف %1؟</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The model file will be removed from disk. You can download it again at any time.</source>
        <translation>ستتم إزالة ملف النموذج من القرص. يمكن تنزيله مرة أخرى في أي وقت.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Delete</source>
        <translation>حذف</translation>
    </message>
</context>
<context>
    <name>AIModelRow</name>
    <message>
        <location filename="../src/ui/qml/settings/AIModelRow.qml" line="+106"/>
        <source>Download</source>
        <translation>تنزيل</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Downloading</source>
        <translation>جارٍ التنزيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1%</source>
        <translation>%1%</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Delete model file</source>
        <translation>حذف ملف النموذج</translation>
    </message>
</context>
<context>
    <name>AIProviderErrorDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderErrorDialog.qml" line="+69"/>
        <source>Copied!</source>
        <translation>تم النسخ!</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Close</source>
        <translation>إغلاق</translation>
    </message>
</context>
<context>
    <name>AIProviderPicker</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderPicker.qml" line="+123"/>
        <source>Search providers…</source>
        <translation>البحث في المزوّدين…</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>No providers match.</source>
        <translation>لا يوجد مزوّدون مطابقون.</translation>
    </message>
    <message>
        <location line="+104"/>
        <source>Add another</source>
        <translation>إضافة مزوّد آخر</translation>
    </message>
</context>
<context>
    <name>AIProviderSetupDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderSetupDialog.qml" line="+86"/>
        <source>Set up %1</source>
        <translation>إعداد %1</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Instance ID</source>
        <translation>معرّف المثيل</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>A unique identifier for this instance.</source>
        <translation>معرّف فريد لهذا المثيل.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>This instance ID is already in use.</source>
        <translation>معرّف المثيل هذا مستخدم بالفعل.</translation>
    </message>
    <message>
        <location line="+104"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add</source>
        <translation>إضافة</translation>
    </message>
</context>
<context>
    <name>AIProviderView</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderView.qml" line="+108"/>
        <source>Providers</source>
        <translation>المزوّدون</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Remove</source>
        <translation>إزالة</translation>
    </message>
    <message>
        <location line="+76"/>
        <source>Configuration</source>
        <translation>التهيئة</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Details</source>
        <translation>التفاصيل</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Models</source>
        <translation>النماذج</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>No models available. Check the connection and configuration.</source>
        <translation>لا توجد نماذج متاحة. تحقق من الاتصال والتهيئة.</translation>
    </message>
</context>
<context>
    <name>AIProvidersOverview</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProvidersOverview.qml" line="+183"/>
        <source>Your providers</source>
        <translation>مزوّدوك</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Add provider</source>
        <translation>إضافة مزوّد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Models from every provider you set up are available to all AI features, including dictation.</source>
        <translation>النماذج من كل المزوّدين الذين تُعدّهم متاحة لجميع ميزات الذكاء الاصطناعي، بما فيها الإملاء الصوتي.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>API keys are stored unencrypted. To protect them, turn on Encrypt sensitive data in the Advanced settings.</source>
        <translation>مفاتيح API مخزّنة دون تشفير. لحمايتها، فعّل «تشفير البيانات الحساسة» في الإعدادات المتقدمة.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No providers yet. Add one to start using AI features.</source>
        <translation>لا يوجد مزوّدون بعد. أضف مزوّدًا لبدء استخدام ميزات الذكاء الاصطناعي.</translation>
    </message>
</context>
<context>
    <name>AISettingsModel</name>
    <message>
        <location filename="../src/ui/settings/ai-settings-model.cpp" line="+73"/>
        <source>Built-in</source>
        <translation>مدمج</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cloud APIs</source>
        <translation>واجهات API سحابية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Self-hosted</source>
        <translation>استضافة ذاتية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Agents</source>
        <translation>الوكلاء</translation>
    </message>
    <message>
        <location line="+283"/>
        <source>No models installed</source>
        <translation>لا توجد نماذج مثبّتة</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n model(s) installed</source>
        <translation>
            <numerusform>لا توجد نماذج مثبّتة</numerusform>
            <numerusform>نموذج واحد مثبّت</numerusform>
            <numerusform>نموذجان مثبّتان</numerusform>
            <numerusform>%n نماذج مثبّتة</numerusform>
            <numerusform>%n نموذجًا مثبّتًا</numerusform>
            <numerusform>%n نموذج مثبّت</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No models found</source>
        <translation>لم يُعثر على نماذج</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n model(s)</source>
        <translation>
            <numerusform>لا توجد نماذج</numerusform>
            <numerusform>نموذج واحد</numerusform>
            <numerusform>نموذجان</numerusform>
            <numerusform>%n نماذج</numerusform>
            <numerusform>%n نموذجًا</numerusform>
            <numerusform>%n نموذج</numerusform>
        </translation>
    </message>
    <message>
        <location line="+123"/>
        <location line="+90"/>
        <source>Not connected</source>
        <translation>غير متصل</translation>
    </message>
</context>
<context>
    <name>AboutSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/AboutSettingsPage.qml" line="+61"/>
        <source>Version %1 - Commit %2
(%3)</source>
        <translation>الإصدار %1 - الإيداع %2
(%3)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Documentation</source>
        <translation>التوثيق</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Report a Bug</source>
        <translation>الإبلاغ عن خطأ</translation>
    </message>
</context>
<context>
    <name>ActionListPanel</name>
    <message>
        <location filename="../src/ui/qml/actions/ActionListPanel.qml" line="+14"/>
        <source>No matching actions</source>
        <translation>لا توجد إجراءات مطابقة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter actions...</source>
        <translation>تصفية الإجراءات...</translation>
    </message>
</context>
<context>
    <name>AddVocabCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+27"/>
        <source>Add Word to Vocabulary</source>
        <translation>إضافة كلمة إلى المفردات</translation>
    </message>
</context>
<context>
    <name>AdvancedSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/AdvancedSettingsPage.qml" line="+35"/>
        <source>Input &amp; Navigation</source>
        <translation>الإدخال والتنقل</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pop on backspace</source>
        <translation>الرجوع بمفتاح Backspace</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pop back in navigation on backspace when no input is present.</source>
        <translation>الرجوع خطوة في التنقل عند الضغط على Backspace إذا كان حقل الإدخال فارغًا.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Activate on single click</source>
        <translation>التفعيل بنقرة واحدة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activate items with a single click instead of requiring a double click.</source>
        <translation>تفعيل العناصر بنقرة واحدة بدلًا من النقر المزدوج.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Wrap navigation</source>
        <translation>التنقل الدائري</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Wrap around to the opposite end when moving past the first or last item.</source>
        <translation>الانتقال إلى الطرف المقابل عند تجاوز العنصر الأول أو الأخير.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>IME handling</source>
        <translation>معالجة IME</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include IME Preedit strings as part of search queries.</source>
        <translation>تضمين نصوص IME قيد التركيب (Preedit) ضمن استعلامات البحث.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keybinding Scheme</source>
        <translation>نمط الاختصارات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Default uses the standard macOS keys (arrows, Ctrl+N/P); Vim uses Ctrl+J/K and Ctrl+H/L; Emacs uses Ctrl+N/P and Ctrl+Opt+B/F for navigation, plus Emacs editing in the search bar.</source>
        <translation>يستخدم النمط الافتراضي مفاتيح macOS القياسية (الأسهم، Ctrl+N/P)؛ ويستخدم Vim المفاتيح Ctrl+J/K وCtrl+H/L؛ ويستخدم Emacs المفاتيح Ctrl+N/P وCtrl+Opt+B/F للتنقل، إضافةً إلى تحرير Emacs في شريط البحث.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Default and Vim use Ctrl+J/K and Ctrl+H/L; Emacs uses Ctrl+N/P and Ctrl+Alt+B/F for navigation, plus Emacs editing in the search bar.</source>
        <translation>يستخدم النمط الافتراضي وVim المفاتيح Ctrl+J/K وCtrl+H/L؛ ويستخدم Emacs المفاتيح Ctrl+N/P وCtrl+Alt+B/F للتنقل، إضافةً إلى تحرير Emacs في شريط البحث.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Search</source>
        <translation>بحث</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Root file search</source>
        <translation>إظهار الملفات في البحث الرئيسي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Files are searched asynchronously, so if enabled you should expect a slight delay for file search results to show up.</source>
        <translation>يجري البحث عن الملفات بشكل غير متزامن، لذا عند تفعيله قد تتأخر نتائج الملفات قليلًا في الظهور.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Favicon Fetching</source>
        <translation>جلب أيقونات المواقع</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The favicon provider used to load favicons where needed. Select &apos;None&apos; to turn off favicon loading.</source>
        <translation>المزوّد المستخدم لتحميل أيقونات المواقع عند الحاجة. اختر «بلا» لإيقاف تحميل أيقونات المواقع.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>System</source>
        <translation>النظام</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Input server</source>
        <translation>خادم الإدخال</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Whether to spawn the input server at startup. This needs to be enabled in order to support snippets, paste to active window, and other features that require input monitoring or injection.</source>
        <translation>تشغيل خادم الإدخال عند بدء التشغيل. يجب تفعيله لدعم المقتطفات واللصق في النافذة النشطة وغيرها من الميزات التي تتطلب مراقبة الإدخال أو حقنه.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Tray icon</source>
        <translation>أيقونة شريط النظام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show the Vicinae icon in the system tray. You may need to restart Vicinae.</source>
        <translation>إظهار أيقونة Vicinae في شريط النظام. قد يلزم إعادة تشغيل Vicinae.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Update notice</source>
        <translation>إشعار التحديث</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show a notice in the launcher when an update is available.</source>
        <translation>إظهار إشعار في المشغّل عند توفر تحديث.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Security</source>
        <translation>الأمان</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Encrypt sensitive data</source>
        <translation>تشفير البيانات الحساسة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Encrypt sensitive data at rest, such as clipboard history and internal databases (OAuth tokens, extension local storage, API keys). Note that some components, such as on-disk clipboard history, may not be retroactively affected when toggling this option. Turning on this option may ask you to unlock your keychain. Requires a restart in order to apply.</source>
        <translation>تشفير البيانات الحساسة المخزّنة، مثل سجل الحافظة وقواعد البيانات الداخلية (رموز OAuth، والتخزين المحلي للإضافات، ومفاتيح API). قد لا تتأثر بعض المكونات بأثر رجعي عند تبديل هذا الخيار، مثل سجل الحافظة المخزّن على القرص. قد يُطلب منك فتح سلسلة المفاتيح عند تفعيل هذا الخيار. يتطلب إعادة التشغيل لتطبيقه.</translation>
    </message>
</context>
<context>
    <name>AgentFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+198"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this agent is shown in model lists.</source>
        <translation>طريقة عرض هذا الوكيل في قوائم النماذج.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Command</source>
        <translation>الأمر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Command that starts the agent in ACP mode, with its arguments.</source>
        <translation>الأمر الذي يشغّل الوكيل في وضع ACP، مع وسائطه.</translation>
    </message>
</context>
<context>
    <name>AiCommandFormView</name>
    <message>
        <location filename="../src/ui/qml/views/AiCommandFormView.qml" line="+29"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Fix Spelling and Grammar</source>
        <translation>تصحيح الإملاء والقواعد</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Prompt</source>
        <translation>الموجِّه</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type { to insert the selected text, the clipboard or an argument. When pasted, the response replaces the selection if there is one.</source>
        <translation>اكتب { لإدراج النص المحدد أو الحافظة أو وسيط. عند اللصق، تحلّ الاستجابة محل التحديد إن وُجد.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Fix the spelling and grammar of {selection}. Keep my wording and tone.</source>
        <translation>صحّح الإملاء والقواعد في {selection}. حافظ على صياغتي وأسلوبي.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Model</source>
        <translation>النموذج</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Output</source>
        <translation>المُخرَجات</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Icon</source>
        <translation>الأيقونة</translation>
    </message>
</context>
<context>
    <name>AiCommandFormViewHost</name>
    <message>
        <location filename="../src/builtins/ai/ai-command-form-view-host.cpp" line="+44"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>تعديل &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Duplicate &quot;%1&quot;</source>
        <translation>تكرار &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Create AI Command</source>
        <translation>إنشاء أمر ذكاء اصطناعي</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Save Command</source>
        <translation>حفظ الأمر</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Create Command</source>
        <translation>إنشاء الأمر</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Copy of %1</source>
        <translation>نسخة من %1</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Selected Text</source>
        <translation>النص المحدد</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clipboard Text or Image</source>
        <translation>نص أو صورة من الحافظة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Argument</source>
        <translation>وسيط</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Default</source>
        <translation>افتراضي</translation>
    </message>
    <message>
        <location line="+81"/>
        <source>Enter a name</source>
        <translation>أدخل اسمًا</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Another command has this name</source>
        <translation>يوجد أمر آخر بهذا الاسم</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter a prompt</source>
        <translation>أدخل موجِّهًا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose a model</source>
        <translation>اختر نموذجًا</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Failed to save command</source>
        <translation>تعذّر حفظ الأمر</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command saved</source>
        <translation>تم حفظ الأمر</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Command created</source>
        <translation>تم إنشاء الأمر</translation>
    </message>
</context>
<context>
    <name>AiCommandRootProvider</name>
    <message>
        <location filename="../src/root-search/ai-commands/ai-command-root-provider.cpp" line="+57"/>
        <source>AI Commands</source>
        <translation>أوامر الذكاء الاصطناعي</translation>
    </message>
</context>
<context>
    <name>AiCommandRun</name>
    <message>
        <location filename="../src/builtins/ai/ai-command-run.cpp" line="+116"/>
        <source>Cancel AI command</source>
        <translation>إلغاء أمر الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>No text selected</source>
        <translation>لا يوجد نص محدد</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Could not paste, copied to clipboard</source>
        <translation>تعذّر اللصق، تم النسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copied to clipboard</source>
        <translation>تم النسخ إلى الحافظة</translation>
    </message>
</context>
<context>
    <name>AiCommands</name>
    <message>
        <location line="-136"/>
        <source>The clipboard is empty</source>
        <translation>الحافظة فارغة</translation>
    </message>
    <message>
        <location line="+200"/>
        <source>No text selected</source>
        <translation>لا يوجد نص محدد</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Fill in the arguments from the root search</source>
        <translation>املأ الوسائط من البحث الرئيسي</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/ai-commands.cpp" line="+19"/>
        <source>Paste in Active App</source>
        <translation>لصق في التطبيق النشط</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to Clipboard</source>
        <translation>نسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open in AI Chat</source>
        <translation>فتح في محادثة الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Set up an AI provider</source>
        <translation>إعداد مزوّد ذكاء اصطناعي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI commands need a language model to rewrite your text. Add an AI provider in the settings.</source>
        <translation>تحتاج أوامر الذكاء الاصطناعي إلى نموذج لغوي لإعادة صياغة النص. أضف مزوّد ذكاء اصطناعي من الإعدادات.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open AI Settings</source>
        <translation>فتح إعدادات الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Run Command</source>
        <translation>تشغيل الأمر</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit Command</source>
        <translation>تعديل الأمر</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Duplicate Command</source>
        <translation>تكرار الأمر</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Create AI Command</source>
        <translation>إنشاء أمر ذكاء اصطناعي</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Delete Command</source>
        <translation>حذف الأمر</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Delete &quot;%1&quot;?</source>
        <translation>حذف &quot;%1&quot;؟</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This AI command and its hotkey will be removed.</source>
        <translation>ستتم إزالة أمر الذكاء الاصطناعي هذا واختصاره.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>حذف</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to delete command</source>
        <translation>تعذّر حذف الأمر</translation>
    </message>
</context>
<context>
    <name>AiCommandsViewHost</name>
    <message>
        <location filename="../src/builtins/ai/ai-commands-view-host.cpp" line="+12"/>
        <source>Search AI commands...</source>
        <translation>البحث في أوامر الذكاء الاصطناعي...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No AI commands yet</source>
        <translation>لا توجد أوامر ذكاء اصطناعي بعد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a command to rewrite the selected text with AI from any app.</source>
        <translation>أنشئ أمرًا لإعادة صياغة النص المحدد بالذكاء الاصطناعي من أي تطبيق.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Model unavailable</source>
        <translation>النموذج غير متاح</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Model</source>
        <translation>النموذج</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unavailable</source>
        <translation>غير متاح</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Output</source>
        <translation>المُخرَجات</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/ai-commands-view-host.hpp" line="+20"/>
        <source>AI Commands ({count})</source>
        <translation>أوامر الذكاء الاصطناعي ({count})</translation>
    </message>
</context>
<context>
    <name>AiExtension</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="+61"/>
        <source>AI</source>
        <translation>الذكاء الاصطناعي</translation>
    </message>
</context>
<context>
    <name>AiPreferences</name>
    <message>
        <location filename="../src/services/ai/ai-preferences.cpp" line="+39"/>
        <source>None</source>
        <translation>بلا</translation>
    </message>
</context>
<context>
    <name>AlertWidget</name>
    <message>
        <location filename="../src/ui/alert/alert.hpp" line="+15"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This action cannot be undone</source>
        <translation>لا يمكن التراجع عن هذا الإجراء</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Confirm</source>
        <translation>تأكيد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
</context>
<context>
    <name>AliasFormView</name>
    <message>
        <location filename="../src/ui/qml/views/AliasFormView.qml" line="+16"/>
        <source>Alias</source>
        <translation>اسم مستعار</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Additional words to index this item against</source>
        <translation>كلمات إضافية لفهرسة هذا العنصر بها</translation>
    </message>
</context>
<context>
    <name>AliasFormViewHost</name>
    <message>
        <location filename="../src/builtins/root/alias-form-view-host.cpp" line="+27"/>
        <source>Set alias - %1</source>
        <translation>تعيين اسم مستعار - %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Submit</source>
        <translation>إرسال</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alias modified</source>
        <translation>تم تعديل الاسم المستعار</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to modify alias</source>
        <translation>تعذّر تعديل الاسم المستعار</translation>
    </message>
</context>
<context>
    <name>AppPreferences</name>
    <message>
        <location filename="../src/services/app-service/app-preferences.hpp" line="+36"/>
        <source>Default action</source>
        <translation>الإجراء الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Action to perform when the return key is pressed. Always default to &apos;launch&apos; if the app has no open window.</source>
        <translation>الإجراء الذي يُنفَّذ عند الضغط على مفتاح Enter. يُستخدم «تشغيل التطبيق» دائمًا إذا لم تكن للتطبيق نافذة مفتوحة.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Focus window</source>
        <translation>التركيز على النافذة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Launch app</source>
        <translation>تشغيل التطبيق</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Launch Prefix</source>
        <translation>بادئة التشغيل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom app launcher to use. Affects applications as well as their sub-actions.</source>
        <translation>مشغّل تطبيقات مخصص للاستخدام. يؤثر في التطبيقات وإجراءاتها الفرعية.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+9"/>
        <location line="+6"/>
        <source>Application directories</source>
        <translation>مجلدات التطبيقات</translation>
    </message>
    <message>
        <location line="-14"/>
        <source>Directories applications are sourced from. The list cannot be modified directly. In order to do so, you need to append additonal paths to the &lt;b&gt;XDG_DATA_DIRS&lt;/b&gt; environment variables.</source>
        <translation>المجلدات التي تُجلب منها التطبيقات. لا يمكن تعديل القائمة مباشرةً، ولفعل ذلك يجب إلحاق مسارات إضافية بمتغير البيئة &lt;b&gt;XDG_DATA_DIRS&lt;/b&gt;.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Directories applications are sourced from.</source>
        <translation>المجلدات التي تُجلب منها التطبيقات.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Directories applications are sourced from. System directories are always scanned and cannot be removed.</source>
        <translation>المجلدات التي تُجلب منها التطبيقات. تُفحص مجلدات النظام دائمًا ولا يمكن إزالتها.</translation>
    </message>
</context>
<context>
    <name>AppRootItem</name>
    <message>
        <location filename="../src/root-search/apps/app-root-provider.cpp" line="+18"/>
        <location line="+24"/>
        <source>Application</source>
        <translation>تطبيق</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where</source>
        <translation>الموقع</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens in terminal</source>
        <translation>يُفتح في الطرفية</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Yes</source>
        <translation>نعم</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No</source>
        <translation>لا</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Open Application</source>
        <translation>فتح التطبيق</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy App ID</source>
        <translation>نسخ معرّف التطبيق</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy App Location</source>
        <translation>نسخ موقع التطبيق</translation>
    </message>
</context>
<context>
    <name>AppRootProvider</name>
    <message>
        <location line="+94"/>
        <source>Applications</source>
        <translation>التطبيقات</translation>
    </message>
</context>
<context>
    <name>AppSelectorModel</name>
    <message>
        <location filename="../src/ui/views/app-selector-model.cpp" line="+18"/>
        <location line="+49"/>
        <source>%1 (Default)</source>
        <translation>%1 (افتراضي)</translation>
    </message>
</context>
<context>
    <name>AppearanceSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/AppearanceSettingsPage.qml" line="+35"/>
        <location line="+7"/>
        <source>Theme</source>
        <translation>السمة</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Font</source>
        <translation>الخط</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Font size</source>
        <translation>حجم الخط</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The base point size used to compute font sizes. Fractional values are accepted. Recommended range is [10.0;12.0].</source>
        <translation>الحجم الأساسي بالنقاط المستخدم لحساب أحجام الخطوط. تُقبل القيم الكسرية. النطاق الموصى به [10.0;12.0].</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>e.g. 11</source>
        <translation>مثال: 11</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Icon Theme</source>
        <translation>سمة الأيقونات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The icon theme used for system icons (applications, mime types, folder icons...). Does not affect builtin Vicinae icons.</source>
        <translation>سمة الأيقونات المستخدمة لأيقونات النظام (التطبيقات، وأنواع MIME، وأيقونات المجلدات...). لا تؤثر في أيقونات Vicinae المدمجة.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Window</source>
        <translation>النافذة</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Window material</source>
        <translation>تأثير خلفية النافذة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Background material applied to the launcher window. Lower the window opacity to see it.</source>
        <translation>خامة الخلفية المطبّقة على نافذة المشغّل. اخفض عتامة النافذة لرؤيتها.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Window opacity</source>
        <translation>عتامة النافذة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. 1.0</source>
        <translation>مثال: 1.0</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Compact mode</source>
        <translation>الوضع المضغوط</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show only the search bar at root; expand when a query is entered.</source>
        <translation>إظهار شريط البحث فقط في الشاشة الرئيسية، وتوسيع النافذة عند إدخال استعلام.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Floating status bar</source>
        <translation>شريط حالة عائم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let the status bar float over the content, which stays slightly visible under it. Disable to keep the content strictly above the status bar.</source>
        <translation>جعل شريط الحالة يطفو فوق المحتوى، فيبقى المحتوى ظاهرًا قليلًا تحته. عطّله لإبقاء المحتوى فوق شريط الحالة تمامًا.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Use layer shell</source>
        <translation>استخدام layer shell</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Anchor the launcher as a Wayland layer surface (wlr-layer-shell) instead of a regular window. May require reopening Vicinae to fully apply.</source>
        <translation>تثبيت المشغّل كسطح طبقة في Wayland (wlr-layer-shell) بدلًا من نافذة عادية. قد يلزم إعادة فتح Vicinae لتطبيق ذلك بالكامل.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Client-side decorations</source>
        <translation>زخرفة النافذة من جهة العميل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let Vicinae draw its own rounded borders and shadow instead of relying on the windowing system.</source>
        <translation>جعل Vicinae يرسم حوافه المستديرة وظله بنفسه بدلًا من الاعتماد على نظام النوافذ.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Corner rounding</source>
        <translation>استدارة الزوايا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Radius of the launcher window corners, in pixels.</source>
        <translation>نصف قطر زوايا نافذة المشغّل، بالبكسل.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>e.g. 10</source>
        <translation>مثال: 10</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Border width</source>
        <translation>عرض الحدود</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Thickness of the launcher window border, in pixels.</source>
        <translation>سماكة حدود نافذة المشغّل، بالبكسل.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>e.g. 3</source>
        <translation>مثال: 3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Shadow size</source>
        <translation>حجم الظل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Size of the drop shadow cast by the launcher window, in pixels.</source>
        <translation>حجم الظل الذي تلقيه نافذة المشغّل، بالبكسل.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>e.g. 12</source>
        <translation>مثال: 12</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Native font rendering</source>
        <translation>تصيير الخطوط الأصلي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the platform&apos;s native text rendering for system-consistent text. Disable for Qt distance-field rendering (usually faster). May require reopening Vicinae to fully apply.</source>
        <translation>استخدام عرض النصوص الأصلي للمنصة ليتسق النص مع النظام. عطّله لاستخدام عرض Qt القائم على حقول المسافة (أسرع عادةً). قد يلزم إعادة فتح Vicinae لتطبيق ذلك بالكامل.</translation>
    </message>
</context>
<context>
    <name>AppleShortcutRootItem</name>
    <message>
        <location filename="../src/root-search/apple-shortcuts/apple-shortcut-root-provider.cpp" line="+66"/>
        <location line="+3"/>
        <source>Apple Shortcut</source>
        <translation>اختصار Apple</translation>
    </message>
</context>
<context>
    <name>AppleShortcutRootProvider</name>
    <message>
        <location line="+30"/>
        <source>Could not load Apple Shortcuts</source>
        <translation>تعذّر تحميل اختصارات Apple</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Apple Shortcuts</source>
        <translation>اختصارات Apple</translation>
    </message>
</context>
<context>
    <name>AppleShortcuts</name>
    <message>
        <location filename="../src/services/apple-shortcuts/apple-shortcuts.mm" line="+36"/>
        <source>Allow Vicinae to control Shortcuts Events in System Settings &gt; Privacy &amp; Security &gt; Automation.</source>
        <translation>اسمح لـ Vicinae بالتحكم في Shortcuts Events من إعدادات النظام &gt; الخصوصية والأمن &gt; الأتمتة.</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+40"/>
        <source>Shortcuts Events is unavailable.</source>
        <translation>Shortcuts Events غير متاح.</translation>
    </message>
    <message>
        <location line="-30"/>
        <source>Could not read Apple Shortcuts.</source>
        <translation>تعذّرت قراءة اختصارات Apple.</translation>
    </message>
</context>
<context>
    <name>AttachmentCard</name>
    <message>
        <location filename="../src/ui/qml/attachments/AttachmentCard.qml" line="+82"/>
        <source>Preparing…</source>
        <translation>جارٍ التحضير…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Remove %1</source>
        <translation>إزالة %1</translation>
    </message>
</context>
<context>
    <name>AttachmentContent</name>
    <message>
        <location filename="../src/ui/quick/attachment-content.cpp" line="+33"/>
        <source>Show in Finder</source>
        <translation>إظهار في Finder</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show in File Explorer</source>
        <translation>إظهار في مستكشف الملفات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show in File Manager</source>
        <translation>إظهار في مدير الملفات</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Could not open the attachment.</source>
        <translation>تعذّر فتح المرفق.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The file is no longer available.</source>
        <translation>الملف لم يعد متاحًا.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not copy the link.</source>
        <translation>تعذّر نسخ الرابط.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The original file is no longer available.</source>
        <translation>الملف الأصلي لم يعد متاحًا.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not copy the file.</source>
        <translation>تعذّر نسخ الملف.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Could not copy the attachment contents.</source>
        <translation>تعذّر نسخ محتويات المرفق.</translation>
    </message>
</context>
<context>
    <name>AttachmentDropArea</name>
    <message>
        <location filename="../src/ui/qml/attachments/AttachmentDropArea.qml" line="+26"/>
        <source>Drop images or text files</source>
        <translation>أفلت الصور أو الملفات النصية</translation>
    </message>
</context>
<context>
    <name>AttachmentMenu</name>
    <message>
        <location filename="../src/ui/qml/attachments/AttachmentMenu.qml" line="+16"/>
        <source>Open</source>
        <translation>فتح</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Preview Image</source>
        <translation>معاينة الصورة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy File</source>
        <translation>نسخ الملف</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Copy Link</source>
        <translation>نسخ الرابط</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Image</source>
        <translation>نسخ الصورة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy Text</source>
        <translation>نسخ النص</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Remove Attachment</source>
        <translation>إزالة المرفق</translation>
    </message>
</context>
<context>
    <name>AttachmentModel</name>
    <message>
        <location filename="../src/ui/quick/attachment-model.cpp" line="+60"/>
        <source>You can attach up to %1 files per message.</source>
        <translation>يمكن إرفاق %1 ملفات كحد أقصى في كل رسالة.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Text attachments must total less than %1 KB per message.</source>
        <translation>يجب أن يقل إجمالي المرفقات النصية عن %1 KB في كل رسالة.</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+27"/>
        <source>Pasted image</source>
        <translation>صورة ملصقة</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>This image could not be read.</source>
        <translation>تعذّرت قراءة هذه الصورة.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This image could not be prepared.</source>
        <translation>تعذّر تحضير هذه الصورة.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Choose an image or a text file.</source>
        <translation>اختر صورة أو ملفًا نصيًا.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file could not be opened.</source>
        <translation>تعذّر فتح هذا الملف.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Files must be smaller than %1 MB.</source>
        <translation>يجب أن يكون حجم الملفات أقل من %1 MB.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file could not be read.</source>
        <translation>تعذّرت قراءة هذا الملف.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This file is too large.</source>
        <translation>هذا الملف كبير جدًا.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+8"/>
        <source>Only images and UTF-8 text files are supported.</source>
        <translation>لا تُدعم إلا الصور والملفات النصية بترميز UTF-8.</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Text files must be smaller than %1 KB.</source>
        <translation>يجب أن يكون حجم الملفات النصية أقل من %1 KB.</translation>
    </message>
</context>
<context>
    <name>AudioCppFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+64"/>
        <source>Keep models loaded</source>
        <translation>إبقاء النماذج محمّلة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How long a model stays in memory after its last use.</source>
        <translation>مدة بقاء النموذج في الذاكرة بعد آخر استخدام له.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unload immediately</source>
        <translation>إخراج من الذاكرة فورًا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 minute</source>
        <translation>دقيقة واحدة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5 minutes</source>
        <translation>5 دقائق</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>15 minutes</source>
        <translation>15 دقيقة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Until Vicinae quits</source>
        <translation>حتى إنهاء Vicinae</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Run models on</source>
        <translation>تشغيل النماذج على</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Falls back to the CPU when no compatible GPU is available.</source>
        <translation>يُستخدم المعالج المركزي (CPU) عند عدم توفر معالج رسومي (GPU) متوافق.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>GPU</source>
        <translation>GPU</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>CPU</source>
        <translation>CPU</translation>
    </message>
</context>
<context>
    <name>AvailableFallbackSection</name>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-model.cpp" line="+50"/>
        <source>Enable fallback</source>
        <translation>تفعيل كأمر احتياطي</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-model.hpp" line="+49"/>
        <source>Available</source>
        <translation>متاح</translation>
    </message>
</context>
<context>
    <name>BashRun</name>
    <message>
        <location filename="../src/builtins/system/bash-tool.cpp" line="+59"/>
        <source>Command timed out.</source>
        <translation>انتهت مهلة الأمر.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not start Bash: %1</source>
        <translation>تعذّر بدء Bash: %1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Command cancelled.</source>
        <translation>أُلغي الأمر.</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>
[Output truncated at 64 KiB]</source>
        <translation>
[اقتُطع المُخرَج عند 64 KiB]</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command crashed.</source>
        <translation>تعطّل تنفيذ الأمر.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Exit code %1</source>
        <translation>رمز الخروج %1</translation>
    </message>
</context>
<context>
    <name>BashTool</name>
    <message>
        <location line="+64"/>
        <source>Enter a Bash command without NUL characters.</source>
        <translation>أدخل أمر Bash لا يحتوي على محارف NUL.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The timeout must be between 1 and 120000 milliseconds.</source>
        <translation>يجب أن تكون المهلة بين 1 و120000 ملّي ثانية.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The working directory must be an existing absolute path.</source>
        <translation>يجب أن يكون مجلد العمل مسارًا مطلقًا موجودًا.</translation>
    </message>
</context>
<context>
    <name>BringToWorkspaceAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="+72"/>
        <source>Bring to current workspace</source>
        <translation>نقل إلى مساحة العمل الحالية</translation>
    </message>
</context>
<context>
    <name>BrowseAppsPreferences</name>
    <message>
        <location filename="../src/builtins/system/browse-apps-preferences.hpp" line="+13"/>
        <source>Sort alphabetically</source>
        <translation>الترتيب أبجديًا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show hidden apps</source>
        <translation>إظهار التطبيقات المخفية</translation>
    </message>
</context>
<context>
    <name>BrowseAppsSection</name>
    <message>
        <location filename="../src/builtins/system/browse-apps-model.cpp" line="+19"/>
        <source>Hidden</source>
        <translation>مخفي</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open Application</source>
        <translation>فتح التطبيق</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copy App ID</source>
        <translation>نسخ معرّف التطبيق</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy App Location</source>
        <translation>نسخ موقع التطبيق</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/browse-apps-model.hpp" line="+32"/>
        <source>Applications ({count})</source>
        <translation>التطبيقات ({count})</translation>
    </message>
</context>
<context>
    <name>BrowseAppsViewHost</name>
    <message>
        <location filename="../src/builtins/system/browse-apps-view-host.cpp" line="+13"/>
        <source>Search apps...</source>
        <translation>البحث في التطبيقات...</translation>
    </message>
</context>
<context>
    <name>BrowseFontsCommand</name>
    <message>
        <location filename="../src/builtins/font/browse-fonts-command.hpp" line="+8"/>
        <source>Search Fonts</source>
        <translation>البحث في الخطوط</translation>
    </message>
</context>
<context>
    <name>BrowserBookmarksSection</name>
    <message>
        <location filename="../src/builtins/browser/browser-bookmarks-model.cpp" line="+38"/>
        <source>Copy URL</source>
        <translation>نسخ عنوان URL</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Title</source>
        <translation>نسخ العنوان</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert to shortcut</source>
        <translation>تحويل إلى اختصار</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Hide Details</source>
        <translation>إخفاء التفاصيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show Details</source>
        <translation>إظهار التفاصيل</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete Bookmark</source>
        <translation>حذف الإشارة المرجعية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete bookmark?</source>
        <translation>حذف الإشارة المرجعية؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&quot;%1&quot; will be removed from your browser. This cannot be undone.</source>
        <translation>ستتم إزالة &quot;%1&quot; من متصفحك. لا يمكن التراجع عن ذلك.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to delete bookmark: %1</source>
        <translation>تعذّر حذف الإشارة المرجعية: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Bookmark deleted</source>
        <translation>تم حذف الإشارة المرجعية</translation>
    </message>
    <message>
        <location filename="../src/builtins/browser/browser-bookmarks-model.hpp" line="+21"/>
        <source>Bookmarks ({count})</source>
        <translation>الإشارات المرجعية ({count})</translation>
    </message>
</context>
<context>
    <name>BrowserBookmarksView</name>
    <message>
        <location filename="../src/ui/qml/views/BrowserBookmarksView.qml" line="+27"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>BrowserBookmarksViewHost</name>
    <message>
        <location filename="../src/builtins/browser/browser-bookmarks-view-host.cpp" line="+59"/>
        <source>Search bookmarks...</source>
        <translation>البحث في الإشارات المرجعية...</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>All Bookmarks</source>
        <translation>كل الإشارات المرجعية</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>Title</source>
        <translation>العنوان</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Folder</source>
        <translation>المجلد</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Added</source>
        <translation>تاريخ الإضافة</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Bookmark access needed</source>
        <translation>يلزم الوصول إلى الإشارات المرجعية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browser extension update needed</source>
        <translation>يلزم تحديث إضافة المتصفح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No browser connected</source>
        <translation>لا يوجد متصفح متصل</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Allow the Vicinae browser extension to read your bookmarks. Your browser will ask you to confirm.</source>
        <translation>اسمح لإضافة Vicinae في المتصفح بقراءة إشاراتك المرجعية. سيطلب منك المتصفح التأكيد.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Update the Vicinae browser extension to search your bookmarks.</source>
        <translation>حدّث إضافة Vicinae في المتصفح للبحث في إشاراتك المرجعية.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You need to connect at least one browser to vicinae using the browser extension in order to use this command.</source>
        <translation>يجب توصيل متصفح واحد على الأقل بـ Vicinae عبر إضافة المتصفح لاستخدام هذا الأمر.</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Allow in %1</source>
        <translation>السماح في %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to request access: %1</source>
        <translation>تعذّر طلب الوصول: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Check your browser to allow access</source>
        <translation>تحقق من متصفحك للسماح بالوصول</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open documentation</source>
        <translation>فتح التوثيق</translation>
    </message>
</context>
<context>
    <name>BrowserExtension</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.hpp" line="+12"/>
        <source>Browser Extension</source>
        <translation>إضافة المتصفح</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Browser extension related commands.</source>
        <translation>أوامر متعلقة بإضافة المتصفح.</translation>
    </message>
</context>
<context>
    <name>BrowserHistorySection</name>
    <message>
        <location filename="../src/builtins/browser/browser-history-model.cpp" line="+36"/>
        <source>Copy URL</source>
        <translation>نسخ عنوان URL</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Title</source>
        <translation>نسخ العنوان</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert to shortcut</source>
        <translation>تحويل إلى اختصار</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Hide Details</source>
        <translation>إخفاء التفاصيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show Details</source>
        <translation>إظهار التفاصيل</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete from History</source>
        <translation>حذف من السجل</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete from history?</source>
        <translation>حذف من السجل؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Every visit to %1 will be removed from your browser history. This cannot be undone.</source>
        <translation>ستتم إزالة كل زيارات %1 من سجل التصفح. لا يمكن التراجع عن ذلك.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to delete from history: %1</source>
        <translation>تعذّر الحذف من السجل: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted from history</source>
        <translation>تم الحذف من السجل</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear Browser History</source>
        <translation>مسح سجل المتصفح</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Browser is no longer connected</source>
        <translation>المتصفح لم يعد متصلًا</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear all %1 history?</source>
        <translation>مسح كل سجل %1؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your entire browsing history in %1 will be deleted. This cannot be undone.</source>
        <translation>سيُحذف سجل التصفح بالكامل في %1. لا يمكن التراجع عن ذلك.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to clear history: %1</source>
        <translation>تعذّر مسح السجل: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>History cleared</source>
        <translation>تم مسح السجل</translation>
    </message>
    <message>
        <location filename="../src/builtins/browser/browser-history-model.hpp" line="+22"/>
        <source>History ({count}+)</source>
        <translation>السجل ({count}+)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>History ({count})</source>
        <translation>السجل ({count})</translation>
    </message>
</context>
<context>
    <name>BrowserHistoryView</name>
    <message>
        <location filename="../src/ui/qml/views/BrowserHistoryView.qml" line="+27"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>BrowserHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/browser/browser-history-view-host.cpp" line="+31"/>
        <source>Search history...</source>
        <translation>البحث في السجل...</translation>
    </message>
    <message>
        <location line="+104"/>
        <source>Title</source>
        <translation>العنوان</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Last Visited</source>
        <translation>آخر زيارة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Visits</source>
        <translation>الزيارات</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>History access needed</source>
        <translation>يلزم الوصول إلى السجل</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browser extension update needed</source>
        <translation>يلزم تحديث إضافة المتصفح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No browser connected</source>
        <translation>لا يوجد متصفح متصل</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Allow the Vicinae browser extension to read your browsing history. Your browser will ask you to confirm.</source>
        <translation>اسمح لإضافة Vicinae في المتصفح بقراءة سجل التصفح. سيطلب منك المتصفح التأكيد.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Update the Vicinae browser extension to search your browsing history.</source>
        <translation>حدّث إضافة Vicinae في المتصفح للبحث في سجل التصفح.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You need to connect at least one browser to vicinae using the browser extension in order to use this command.</source>
        <translation>يجب توصيل متصفح واحد على الأقل بـ Vicinae عبر إضافة المتصفح لاستخدام هذا الأمر.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Allow in %1</source>
        <translation>السماح في %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to request access: %1</source>
        <translation>تعذّر طلب الوصول: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Check your browser to allow access</source>
        <translation>تحقق من متصفحك للسماح بالوصول</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open documentation</source>
        <translation>فتح التوثيق</translation>
    </message>
</context>
<context>
    <name>BrowserTabActionGenerator</name>
    <message>
        <location filename="../src/actions/browser-tab-actions.hpp" line="+24"/>
        <source>Switch to tab</source>
        <translation>التبديل إلى علامة التبويب</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to switch to tab: %1</source>
        <translation>تعذّر التبديل إلى علامة التبويب: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Convert to shortcut</source>
        <translation>تحويل إلى اختصار</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Close tab</source>
        <translation>إغلاق علامة التبويب</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to close tab: %1</source>
        <translation>تعذّر إغلاق علامة التبويب: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy URL</source>
        <translation>نسخ عنوان URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Title</source>
        <translation>نسخ العنوان</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy ID</source>
        <translation>نسخ المعرّف</translation>
    </message>
</context>
<context>
    <name>BrowserTabProvider</name>
    <message>
        <location filename="../src/root-search/browser-tabs/browser-tabs-provider.hpp" line="+69"/>
        <source>Browser Tabs</source>
        <translation>علامات تبويب المتصفح</translation>
    </message>
</context>
<context>
    <name>BrowserTabRootItem</name>
    <message>
        <location line="-51"/>
        <source>Browser Tab</source>
        <translation>علامة تبويب المتصفح</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Tab</source>
        <translation>علامة تبويب</translation>
    </message>
</context>
<context>
    <name>BrowserTabsSection</name>
    <message>
        <location filename="../src/builtins/browser/browser-tabs-model.cpp" line="+13"/>
        <source>Muted</source>
        <translation>مكتوم</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Playing</source>
        <translation>قيد التشغيل</translation>
    </message>
    <message>
        <location filename="../src/builtins/browser/browser-tabs-model.hpp" line="+22"/>
        <source>Playing Media ({count})</source>
        <translation>وسائط قيد التشغيل ({count})</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tabs ({count})</source>
        <translation>علامات التبويب ({count})</translation>
    </message>
</context>
<context>
    <name>BrowserTabsViewHost</name>
    <message>
        <location filename="../src/builtins/browser/browser-tabs-view-host.cpp" line="+12"/>
        <source>Search, focus and close tabs</source>
        <translation>البحث في علامات التبويب والتبديل إليها وإغلاقها</translation>
    </message>
</context>
<context>
    <name>BuiltinIconsSection</name>
    <message>
        <location filename="../src/builtins/vicinae/builtin-icons-model.cpp" line="+15"/>
        <source>Copy Icon Name</source>
        <translation>نسخ اسم الأيقونة</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/builtin-icons-model.hpp" line="+20"/>
        <source>Icons ({count})</source>
        <translation>الأيقونات ({count})</translation>
    </message>
</context>
<context>
    <name>BuiltinIconsViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/builtin-icons-view-host.cpp" line="+10"/>
        <source>Search icons...</source>
        <translation>البحث في الأيقونات...</translation>
    </message>
</context>
<context>
    <name>CalcHistoryListView</name>
    <message>
        <location filename="../src/ui/qml/views/CalcHistoryListView.qml" line="+13"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>CalcHistorySection</name>
    <message>
        <location filename="../src/builtins/calculator/calc-history-model.cpp" line="+39"/>
        <source>Copy answer</source>
        <translation>نسخ الناتج</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy question</source>
        <translation>نسخ العملية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy question and answer</source>
        <translation>نسخ العملية والناتج</translation>
    </message>
</context>
<context>
    <name>CalcHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/calculator/calc-history-view-host.cpp" line="+92"/>
        <source>Search past calculations...</source>
        <translation>البحث في العمليات الحسابية السابقة...</translation>
    </message>
</context>
<context>
    <name>CalcLiveSection</name>
    <message>
        <location line="-14"/>
        <source>Copy unformatted answer</source>
        <translation>نسخ الناتج دون تنسيق</translation>
    </message>
    <message>
        <location filename="../src/builtins/calculator/calc-history-view-host.hpp" line="+28"/>
        <source>Calculator</source>
        <translation>الآلة الحاسبة</translation>
    </message>
</context>
<context>
    <name>CalculatorExtension</name>
    <message>
        <location filename="../src/builtins/calculator/calculator-extension.hpp" line="+95"/>
        <source>Calculator</source>
        <translation>الآلة الحاسبة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Do maths, convert units or search past calculations...</source>
        <translation>إجراء العمليات الحسابية أو تحويل الوحدات أو البحث في العمليات السابقة...</translation>
    </message>
</context>
<context>
    <name>CalculatorHistoryCommand</name>
    <message>
        <location line="-78"/>
        <source>Calculator history</source>
        <translation>سجل الآلة الحاسبة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse past calculations. You need to copy the result of a calculation for it to be saved in history.</source>
        <translation>تصفح العمليات الحسابية السابقة. يجب نسخ ناتج العملية حتى يُحفظ في السجل.</translation>
    </message>
</context>
<context>
    <name>CalculatorPreferences</name>
    <message>
        <location line="+56"/>
        <source>Calculator Backend</source>
        <translation>محرّك الآلة الحاسبة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Which backend to use to perform calculations</source>
        <translation>المحرّك المستخدم لإجراء العمليات الحسابية</translation>
    </message>
</context>
<context>
    <name>CalculatorRefreshRatesCommand</name>
    <message>
        <location line="-46"/>
        <source>Refresh Exchange Rates</source>
        <translation>تحديث أسعار الصرف</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Refresh exchange rates used by the calculator to provide currency conversion features. Not all backends may support currency conversions or manually refreshing the rates.</source>
        <translation>تحديث أسعار الصرف التي تستخدمها الآلة الحاسبة لتحويل العملات. قد لا تدعم كل المحرّكات تحويل العملات أو تحديث الأسعار يدويًا.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>%1 can&apos;t refresh rates</source>
        <translation>لا يمكن لـ %1 تحديث الأسعار</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refreshing rates...</source>
        <translation>جارٍ تحديث الأسعار...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Rates successfully refreshed</source>
        <translation>تم تحديث الأسعار بنجاح</translation>
    </message>
</context>
<context>
    <name>CalculatorResultDelegate</name>
    <message>
        <location filename="../src/ui/qml/list/CalculatorResultDelegate.qml" line="+61"/>
        <source>Expression</source>
        <translation>التعبير</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Result</source>
        <translation>النتيجة</translation>
    </message>
</context>
<context>
    <name>CalculatorService</name>
    <message>
        <location filename="../src/services/calculator-service/calculator-service.cpp" line="+125"/>
        <source>Pinned</source>
        <translation>مثبّت</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Today</source>
        <translation>اليوم</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>This week</source>
        <translation>هذا الأسبوع</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>This month</source>
        <translation>هذا الشهر</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>This year</source>
        <translation>هذا العام</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>A few years ago</source>
        <translation>قبل بضع سنوات</translation>
    </message>
</context>
<context>
    <name>ChangeEmojiSkinToneAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+102"/>
        <source>%1 skin tone</source>
        <translation>لون البشرة: %1</translation>
    </message>
</context>
<context>
    <name>ChatComposer</name>
    <message>
        <location filename="../src/ui/qml/controls/ChatComposer.qml" line="+221"/>
        <source>Attach images or text files</source>
        <translation>إرفاق صور أو ملفات نصية</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Choose a model</source>
        <translation>اختيار نموذج</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Reasoning</source>
        <translation>الاستدلال</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reasoning effort: %1</source>
        <translation>مستوى الاستدلال: %1</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Stop response</source>
        <translation>إيقاف الرد</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Send message</source>
        <translation>إرسال الرسالة</translation>
    </message>
</context>
<context>
    <name>ChatConversation</name>
    <message>
        <location filename="../src/ui/qml/chat/ChatConversation.qml" line="+64"/>
        <source>Find in conversation…</source>
        <translation>البحث في المحادثة…</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add an AI provider to start a conversation.</source>
        <translation>أضف مزوّد ذكاء اصطناعي لبدء محادثة.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Set up AI</source>
        <translation>إعداد الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Ask anything…</source>
        <translation>اسأل عن أي شيء…</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ask a follow-up…</source>
        <translation>اطرح سؤال متابعة…</translation>
    </message>
</context>
<context>
    <name>ChatDocumentBlock</name>
    <message numerus="yes">
        <location filename="../src/ui/qml/views/ChatDocumentBlock.qml" line="+130"/>
        <source>%n tool calls</source>
        <translation>
            <numerusform>لا توجد استدعاءات للأدوات</numerusform>
            <numerusform>استدعاء واحد لأداة</numerusform>
            <numerusform>استدعاءان للأدوات</numerusform>
            <numerusform>%n استدعاءات للأدوات</numerusform>
            <numerusform>%n استدعاءً للأدوات</numerusform>
            <numerusform>%n استدعاء للأدوات</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 · %2</source>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Thinking</source>
        <translation>التفكير</translation>
    </message>
</context>
<context>
    <name>ChatGreeting</name>
    <message>
        <location filename="../src/ui/qml/views/ChatGreeting.qml" line="+13"/>
        <source>Hello</source>
        <translation>مرحبًا</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Good morning</source>
        <translation>صباح الخير</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Good afternoon</source>
        <translation>مساء الخير</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Good evening</source>
        <translation>مساء الخير</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Choose a model to start chatting.</source>
        <translation>اختر نموذجًا لبدء المحادثة.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>What can I help with?</source>
        <translation>كيف يمكنني المساعدة؟</translation>
    </message>
</context>
<context>
    <name>ChatSession</name>
    <message>
        <location filename="../src/builtins/ai/chat-session.cpp" line="+77"/>
        <source>Read</source>
        <translation>قراءة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Edit</source>
        <translation>تعديل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>حذف</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move</source>
        <translation>نقل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search</source>
        <translation>بحث</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run Command</source>
        <translation>تشغيل أمر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Think</source>
        <translation>تفكير</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fetch</source>
        <translation>جلب</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Switch Mode</source>
        <translation>تبديل الوضع</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool</source>
        <translation>أداة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Load Tools</source>
        <translation>تحميل الأدوات</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Could not open conversation.</source>
        <translation>تعذّر فتح المحادثة.</translation>
    </message>
    <message>
        <location line="+130"/>
        <source>This conversation was deleted.</source>
        <translation>حُذفت هذه المحادثة.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose a model that supports images for this conversation.</source>
        <translation>اختر نموذجًا يدعم الصور لهذه المحادثة.</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Reasoning effort</source>
        <translation>مستوى الاستدلال</translation>
    </message>
    <message>
        <location line="+199"/>
        <source>Attachment</source>
        <translation>مرفق</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview unavailable</source>
        <translation>المعاينة غير متاحة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>File unavailable</source>
        <translation>الملف غير متاح</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>File</source>
        <translation>ملف</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 · %2</source>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>This response was interrupted.</source>
        <translation>انقطع هذا الرد.</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/chat-session.hpp" line="+84"/>
        <source>New chat</source>
        <translation>محادثة جديدة</translation>
    </message>
</context>
<context>
    <name>ChatSidebar</name>
    <message>
        <location filename="../src/ui/qml/chat/ChatSidebar.qml" line="+80"/>
        <source>Hide sidebar</source>
        <translation>إخفاء الشريط الجانبي</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search conversations</source>
        <translation>البحث في المحادثات</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>New chat</source>
        <translation>محادثة جديدة</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Conversation title</source>
        <translation>عنوان المحادثة</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Rename…</source>
        <translation>إعادة التسمية…</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Delete…</source>
        <translation>حذف…</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Your conversations will appear here.</source>
        <translation>ستظهر محادثاتك هنا.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI settings</source>
        <translation>إعدادات الذكاء الاصطناعي</translation>
    </message>
</context>
<context>
    <name>ChatTranscript</name>
    <message>
        <location filename="../src/ui/qml/views/ChatTranscript.qml" line="+168"/>
        <source>Jump to latest</source>
        <translation>الانتقال إلى الأحدث</translation>
    </message>
</context>
<context>
    <name>ChatWindow</name>
    <message>
        <location filename="../src/ui/qml/chat/ChatWindow.qml" line="+30"/>
        <source>%1 — Vicinae</source>
        <translation>%1 — Vicinae</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>AI Chat — Vicinae</source>
        <translation>محادثة الذكاء الاصطناعي — Vicinae</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Show sidebar</source>
        <translation>إظهار الشريط الجانبي</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+19"/>
        <source>New chat</source>
        <translation>محادثة جديدة</translation>
    </message>
    <message>
        <location line="-18"/>
        <source>Conversation title</source>
        <translation>عنوان المحادثة</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Conversation actions</source>
        <translation>إجراءات المحادثة</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Dismiss</source>
        <translation>تجاهل</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Find in conversation…</source>
        <translation>البحث في المحادثة…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename…</source>
        <translation>إعادة التسمية…</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Delete…</source>
        <translation>حذف…</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Delete conversation?</source>
        <translation>حذف المحادثة؟</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>“%1” and its attachments will be permanently deleted.</source>
        <translation>سيتم حذف “%1” ومرفقاتها نهائيًا.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete</source>
        <translation>حذف</translation>
    </message>
    <message>
        <location filename="../src/ui/windows/chat-window.cpp" line="+158"/>
        <source>Could not delete conversation.</source>
        <translation>تعذّر حذف المحادثة.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Could not open conversation search.</source>
        <translation>تعذّر فتح البحث في المحادثة.</translation>
    </message>
</context>
<context>
    <name>ClearBrowserHistoryCommand</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="+128"/>
        <source>Clear Browser History</source>
        <translation>مسح سجل المتصفح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clear the browsing history of all connected browsers that allowed history access</source>
        <translation>مسح سجل التصفح في كل المتصفحات المتصلة التي سمحت بالوصول إلى السجل</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>No browser connected</source>
        <translation>لا يوجد متصفح متصل</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>No browser allowed history access</source>
        <translation>لم يسمح أي متصفح بالوصول إلى السجل</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear browser history?</source>
        <translation>مسح سجل المتصفح؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your entire browsing history in %1 will be deleted. This cannot be undone.</source>
        <translation>سيُحذف سجل التصفح بالكامل في %1. لا يمكن التراجع عن هذا الإجراء.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Failed to clear history: %1</source>
        <translation>تعذّر مسح السجل: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>History cleared</source>
        <translation>تم مسح السجل</translation>
    </message>
</context>
<context>
    <name>ClearClipboardHistoryCommand</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-extension.cpp" line="+38"/>
        <source>Clear Clipboard History</source>
        <translation>مسح سجل الحافظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clear the clipboard history</source>
        <translation>مسح سجل الحافظة</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Your clipboard history will be gone forever :(</source>
        <translation>سيُحذف سجل الحافظة نهائيًا :(</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to clear clipboard history</source>
        <translation>تعذّر مسح سجل الحافظة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clipboard history cleared</source>
        <translation>تم مسح سجل الحافظة</translation>
    </message>
</context>
<context>
    <name>ClipboardClearCommand</name>
    <message>
        <location line="-43"/>
        <source>Clear Current Clipboard Data</source>
        <translation>مسح محتوى الحافظة الحالي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clear the current content of the clipboard</source>
        <translation>مسح المحتوى الحالي للحافظة</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to clear clipboard</source>
        <translation>تعذّر مسح الحافظة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clipboard cleared</source>
        <translation>تم مسح الحافظة</translation>
    </message>
</context>
<context>
    <name>ClipboardExtension</name>
    <message>
        <location line="+37"/>
        <source>Search Clipboard History</source>
        <translation>البحث في سجل الحافظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find entries in your clipboard history.</source>
        <translation>البحث عن عناصر في سجل الحافظة.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Read Clipboard Entry</source>
        <translation>قراءة عنصر من الحافظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the full text of a clipboard history entry.</source>
        <translation>قراءة النص الكامل لعنصر من سجل الحافظة.</translation>
    </message>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-extension.hpp" line="+13"/>
        <source>Clipboard</source>
        <translation>الحافظة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>System clipboard integration</source>
        <translation>التكامل مع حافظة النظام</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryCommand</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-history-command.hpp" line="+12"/>
        <source>Clipboard History</source>
        <translation>سجل الحافظة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse your clipboard&apos;s history, pin, edit and remove entries.</source>
        <translation>تصفح سجل الحافظة، وتثبيت العناصر وتعديلها وإزالتها.</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryPreferences</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-preferences.hpp" line="+137"/>
        <source>Default Action</source>
        <translation>الإجراء الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default action to perform on pressing return. Paste is only available if your environment supports it.</source>
        <translation>الإجراء الافتراضي عند الضغط على Enter. لا يتوفر اللصق إلا إذا كانت بيئة سطح المكتب تدعمه.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Paste</source>
        <translation>لصق</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
</context>
<context>
    <name>ClipboardHistorySection</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-model.cpp" line="+43"/>
        <source>Failed to read clipboard data</source>
        <translation>تعذّر قراءة بيانات الحافظة</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Open Settings</source>
        <translation>فتح الإعدادات</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Open</source>
        <translation>فتح</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryView</name>
    <message>
        <location filename="../src/ui/qml/views/ClipboardHistoryView.qml" line="+205"/>
        <source>Type</source>
        <translation>النوع</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Size</source>
        <translation>الحجم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied at</source>
        <translation>وقت النسخ</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>Preview not available for this content type</source>
        <translation>المعاينة غير متاحة لهذا النوع من المحتوى</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-view-host.cpp" line="+75"/>
        <source>All</source>
        <translation>الكل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Text</source>
        <translation>نص</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Images</source>
        <translation>صور</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Links</source>
        <translation>روابط</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Files</source>
        <translation>ملفات</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Browse clipboard history...</source>
        <translation>تصفح سجل الحافظة...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clipboard monitoring unavailable</source>
        <translation>مراقبة الحافظة غير متاحة</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Pause clipboard</source>
        <translation>إيقاف الحافظة مؤقتًا</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Resume clipboard</source>
        <translation>استئناف الحافظة</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n Items</source>
        <translation>
            <numerusform>لا توجد عناصر</numerusform>
            <numerusform>عنصر واحد</numerusform>
            <numerusform>عنصران</numerusform>
            <numerusform>%n عناصر</numerusform>
            <numerusform>%n عنصرًا</numerusform>
            <numerusform>%n عنصر</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Decryption failed</source>
        <translation>فشل فك التشفير</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Vicinae could not decrypt the data for this selection. It was most likely encrypted with a different key and cannot be recovered. You can remove this entry from the history.</source>
        <translation>تعذّر على Vicinae فك تشفير بيانات هذا العنصر. على الأرجح شُفّرت بمفتاح مختلف ولا يمكن استعادتها. يمكنك إزالة هذا العنصر من السجل.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Data unavailable</source>
        <translation>البيانات غير متاحة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The data for this selection could not be found on disk.</source>
        <translation>تعذّر العثور على بيانات هذا العنصر على القرص.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data is encrypted</source>
        <translation>البيانات مشفّرة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data for this selection was previously encrypted but the clipboard is not currently configured to use encryption. You should be able to fix this by enabling it in the settings.</source>
        <translation>شُفّرت بيانات هذا العنصر سابقًا، لكن الحافظة غير مضبوطة حاليًا لاستخدام التشفير. يمكن حل ذلك بتفعيل التشفير في الإعدادات.</translation>
    </message>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-view-host.hpp" line="+106"/>
        <source>Loading...</source>
        <translation>جارٍ التحميل...</translation>
    </message>
</context>
<context>
    <name>ClipboardPreferences</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-preferences.hpp" line="-79"/>
        <source>Clipboard monitoring</source>
        <translation>مراقبة الحافظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Whether new clipboard selections are appended to the history</source>
        <translation>إضافة العناصر المنسوخة الجديدة إلى السجل</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Ignore Passwords</source>
        <translation>تجاهل كلمات المرور</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ignore selections that can be identified as a password. May not work with all apps.</source>
        <translation>تجاهل العناصر التي يمكن تمييزها ككلمات مرور. قد لا يعمل ذلك مع كل التطبيقات.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Preserve tagged</source>
        <translation>الاحتفاظ بالعناصر الموسومة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Never evict or mass delete selections that have been explicitly tagged (pinned, custom keyword)</source>
        <translation>عدم حذف العناصر الموسومة صراحةً (المثبّتة أو ذات الكلمات المفتاحية المخصصة) تلقائيًا أو ضمن الحذف الجماعي</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Excluded apps</source>
        <translation>التطبيقات المستثناة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Never add selections copied from these apps to the history</source>
        <translation>عدم إضافة العناصر المنسوخة من هذه التطبيقات إلى السجل</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Eviction threshold</source>
        <translation>مدة الاحتفاظ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically delete selections older than this threshold</source>
        <translation>حذف العناصر الأقدم من هذه المدة تلقائيًا</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Never</source>
        <translation>أبدًا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>15 minutes</source>
        <translation>15 دقيقة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 hour</source>
        <translation>ساعة واحدة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 day</source>
        <translation>يوم واحد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 week</source>
        <translation>أسبوع واحد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 month</source>
        <translation>شهر واحد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 year</source>
        <translation>سنة واحدة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Erase on startup</source>
        <translation>المسح عند بدء التشغيل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Erase clipboard history every time the vicinae server is started</source>
        <translation>مسح سجل الحافظة في كل مرة يبدأ فيها خادم Vicinae</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Image tagging model</source>
        <translation>نموذج وسم الصور</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model used to automatically title and tag copied images</source>
        <translation>النموذج المستخدم لإضافة عناوين ووسوم تلقائيًا للصور المنسوخة</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>None</source>
        <translation>بلا</translation>
    </message>
</context>
<context>
    <name>ClipboardService</name>
    <message>
        <location filename="../src/services/clipboard/clipboard-service.cpp" line="+596"/>
        <source>Image (%1x%2)</source>
        <translation>صورة (%1x%2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Image</source>
        <translation>صورة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown</source>
        <translation>غير معروف</translation>
    </message>
</context>
<context>
    <name>CloseWindowAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="-37"/>
        <source>Close window</source>
        <translation>إغلاق النافذة</translation>
    </message>
</context>
<context>
    <name>CommandLineSection</name>
    <message>
        <location filename="../src/builtins/system/system-run-model.cpp" line="+38"/>
        <source>Open in %1 (hold)</source>
        <translation>فتح في %1 (مع إبقاء النافذة مفتوحة)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open in %1</source>
        <translation>فتح في %1</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/system-run-model.hpp" line="+49"/>
        <source>Execute query</source>
        <translation>تنفيذ الاستعلام</translation>
    </message>
</context>
<context>
    <name>CommandListView</name>
    <message>
        <location filename="../src/ui/qml/views/CommandListView.qml" line="+13"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>CommandRootItem</name>
    <message>
        <location filename="../src/root-search/extensions/extension-root-provider.cpp" line="+28"/>
        <location line="+49"/>
        <source>Command</source>
        <translation>أمر</translation>
    </message>
    <message>
        <location line="-44"/>
        <location line="+28"/>
        <source>Open command</source>
        <translation>فتح الأمر</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>Copy extension path</source>
        <translation>نسخ مسار الإضافة</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Internal Command</source>
        <translation>أمر داخلي</translation>
    </message>
</context>
<context>
    <name>CompletionPopup</name>
    <message>
        <location filename="../src/ui/qml/controls/CompletionPopup.qml" line="+15"/>
        <source>Filter...</source>
        <translation>تصفية...</translation>
    </message>
</context>
<context>
    <name>ConfigGlobalShortcuts</name>
    <message>
        <location filename="../src/services/global-shortcuts/config-global-shortcuts.cpp" line="+25"/>
        <source>Toggle Vicinae</source>
        <translation>إظهار/إخفاء Vicinae</translation>
    </message>
</context>
<context>
    <name>ConversationHistoryCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-36"/>
        <source>Browse AI Conversations</source>
        <translation>تصفح محادثات الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reopen and continue previous AI conversations.</source>
        <translation>إعادة فتح محادثات الذكاء الاصطناعي السابقة ومتابعتها.</translation>
    </message>
</context>
<context>
    <name>ConversationHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/ai/conversation-history-view-host.hpp" line="+30"/>
        <source>Filter conversations...</source>
        <translation>تصفية المحادثات...</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open Conversation</source>
        <translation>فتح المحادثة</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Delete Conversation</source>
        <translation>حذف المحادثة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not delete conversation.</source>
        <translation>تعذّر حذف المحادثة.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Could not load conversations.</source>
        <translation>تعذّر تحميل المحادثات.</translation>
    </message>
</context>
<context>
    <name>ConversationListModel</name>
    <message>
        <location filename="../src/builtins/ai/conversation-list-model.cpp" line="+29"/>
        <source>Today</source>
        <translation>اليوم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yesterday</source>
        <translation>أمس</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Previous 7 days</source>
        <translation>آخر 7 أيام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Older</source>
        <translation>أقدم</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Could not load conversations.</source>
        <translation>تعذّر تحميل المحادثات.</translation>
    </message>
</context>
<context>
    <name>ConversationStore</name>
    <message>
        <location filename="../src/server.cpp" line="+448"/>
        <source>Could not save conversation.</source>
        <translation>تعذّر حفظ المحادثة.</translation>
    </message>
    <message>
        <location filename="../src/services/ai/conversation-store.cpp" line="+355"/>
        <source>Tool execution was interrupted; no result was recorded.</source>
        <translation>انقطع تنفيذ الأداة، ولم تُسجَّل أي نتيجة.</translation>
    </message>
</context>
<context>
    <name>CopyCalculatorAnswerAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+29"/>
        <source>Answer copied to clipboard</source>
        <translation>تم نسخ الناتج إلى الحافظة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to copy answer</source>
        <translation>تعذّر نسخ الناتج</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy Result</source>
        <translation>نسخ النتيجة</translation>
    </message>
</context>
<context>
    <name>CopyCalculatorQuestionAndAnswerAction</name>
    <message>
        <location line="+18"/>
        <source>Answer copied to clipboard</source>
        <translation>تم نسخ الناتج إلى الحافظة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to copy answer</source>
        <translation>تعذّر نسخ الناتج</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy Question And Answer</source>
        <translation>نسخ العملية والناتج</translation>
    </message>
</context>
<context>
    <name>CopyClipboardSelection</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+33"/>
        <source>Selection copied to clipboard</source>
        <translation>تم نسخ العنصر إلى الحافظة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to copy to clipboard</source>
        <translation>تعذّر النسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy to clipboard</source>
        <translation>نسخ إلى الحافظة</translation>
    </message>
</context>
<context>
    <name>CopyItemDeeplink</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="+99"/>
        <source>Deeplink copied in clipboard</source>
        <translation>تم نسخ الرابط العميق إلى الحافظة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Deeplink</source>
        <translation>نسخ الرابط العميق</translation>
    </message>
</context>
<context>
    <name>CopyShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="+269"/>
        <source>Copied to clipboard</source>
        <translation>تم النسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy shortcut</source>
        <translation>نسخ الاختصار</translation>
    </message>
</context>
<context>
    <name>CopyToClipboardAction</name>
    <message>
        <location filename="../src/actions/clipboard-actions.hpp" line="+21"/>
        <source>Copied to clipboard</source>
        <translation>تم النسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy to clipboard</source>
        <translation>نسخ إلى الحافظة</translation>
    </message>
</context>
<context>
    <name>CreateAiCommandCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="+22"/>
        <source>Create AI Command</source>
        <translation>إنشاء أمر ذكاء اصطناعي</translation>
    </message>
</context>
<context>
    <name>CreateDictationStyleCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+46"/>
        <source>Create Dictation Style</source>
        <translation>إنشاء نمط إملاء صوتي</translation>
    </message>
</context>
<context>
    <name>CreateExtensionCommand</name>
    <message>
        <location filename="../src/builtins/developer/developer-extension.hpp" line="+10"/>
        <source>Create Extension</source>
        <translation>إنشاء إضافة</translation>
    </message>
</context>
<context>
    <name>CreateExtensionFormView</name>
    <message>
        <location filename="../src/ui/qml/views/CreateExtensionFormView.qml" line="+16"/>
        <source>Author</source>
        <translation>المؤلف</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>If you plan on submitting your extension to the &lt;a href=&quot;vicinae://launch/core/store&quot;&gt;Vicinae store&lt;/a&gt;, this must exactly match your GitHub handle. Otherwise, you can set it to anything.</source>
        <translation>إذا كنت تنوي إرسال إضافتك إلى &lt;a href=&quot;vicinae://launch/core/store&quot;&gt;متجر Vicinae&lt;/a&gt;، فيجب أن يطابق هذا اسم مستخدمك على GitHub تمامًا. وإلا فيمكنك تعيين أي قيمة.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Username</source>
        <translation>اسم المستخدم</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Extension Title</source>
        <translation>عنوان الإضافة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>My Extension</source>
        <translation>إضافتي</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+43"/>
        <source>Description</source>
        <translation>الوصف</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>An extension that does super cool things</source>
        <translation>إضافة تقوم بأشياء رائعة جدًا</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Location</source>
        <translation>الموقع</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Command Title</source>
        <translation>عنوان الأمر</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>My Wonderful Command</source>
        <translation>أمري الرائع</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>My command does this, and that...</source>
        <translation>يقوم أمري بهذا وذاك...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Template</source>
        <translation>القالب</translation>
    </message>
</context>
<context>
    <name>CreateExtensionSuccessViewHost</name>
    <message>
        <location filename="../src/builtins/developer/create-extension-success-view-host.cpp" line="+8"/>
        <source>
# Extension successfully created

Your new extension %1 has been succesfully created at `%2`.

For commands from this extension to be picked up by Vicinae, you need to run your extension in development mode at least once:

```bash
cd &apos;%2&apos;
npm install
npm run dev
```

You can learn more about extension development in the [Vicinae documentation](https://docs.vicinae.com/).
</source>
        <translation>
# تم إنشاء الإضافة بنجاح

تم إنشاء إضافتك الجديدة %1 بنجاح في `%2`.

لكي يتعرّف Vicinae على أوامر هذه الإضافة، يجب تشغيلها في وضع التطوير مرة واحدة على الأقل:

```bash
cd &apos;%2&apos;
npm install
npm run dev
```

يمكنك معرفة المزيد عن تطوير الإضافات في [توثيق Vicinae](https://docs.vicinae.com/).
</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Open in %1</source>
        <translation>فتح في %1</translation>
    </message>
</context>
<context>
    <name>CreateExtensionViewHost</name>
    <message>
        <location filename="../src/builtins/developer/create-extension-view-host.cpp" line="+37"/>
        <source>Create extension</source>
        <translation>إنشاء إضافة</translation>
    </message>
    <message>
        <location line="+19"/>
        <location line="+4"/>
        <location line="+19"/>
        <location line="+5"/>
        <source>Min. 3 chars</source>
        <translation>3 أحرف على الأقل</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>Min. 16 chars</source>
        <translation>16 حرفًا على الأقل</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Must exist</source>
        <translation>يجب أن يكون موجودًا</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Form has errors</source>
        <translation>يحتوي النموذج على أخطاء</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Failed to create extension</source>
        <translation>تعذّر إنشاء الإضافة</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Extension created!</source>
        <translation>تم إنشاء الإضافة!</translation>
    </message>
</context>
<context>
    <name>CreateNoteCommand</name>
    <message>
        <location filename="../src/builtins/notes/notes-extension.hpp" line="+17"/>
        <source>Create Note</source>
        <translation>إنشاء ملاحظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write a Markdown note in a dedicated window.</source>
        <translation>كتابة ملاحظة بتنسيق Markdown في نافذة مخصصة.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Title</source>
        <translation>العنوان</translation>
    </message>
</context>
<context>
    <name>CreateShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-53"/>
        <source>Create shortcut</source>
        <translation>إنشاء اختصار</translation>
    </message>
</context>
<context>
    <name>CreateShortcutCommand</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-extension.hpp" line="+13"/>
        <source>Create Shortcut</source>
        <translation>إنشاء اختصار</translation>
    </message>
</context>
<context>
    <name>CreateShortcutFromActiveBrowserTabCommand</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="-133"/>
        <source>Create Shortcut from Active Tab</source>
        <translation>إنشاء اختصار من علامة التبويب النشطة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Create a vicinae shortcut from the currently active browser tab. May yield unexpected results if many browsers are connected at once.</source>
        <translation>إنشاء اختصار Vicinae من علامة التبويب النشطة حاليًا في المتصفح. قد تكون النتائج غير متوقعة إذا كانت عدة متصفحات متصلة في الوقت نفسه.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No active tab!</source>
        <translation>لا توجد علامة تبويب نشطة!</translation>
    </message>
</context>
<context>
    <name>CreateSnippetCommand</name>
    <message>
        <location filename="../src/builtins/snippet/create-snippet-command.hpp" line="+10"/>
        <source>Create Snippet</source>
        <translation>إنشاء مقتطف</translation>
    </message>
</context>
<context>
    <name>CustomAgentFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-78"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>طريقة عرض هذا الخادم في قوائم النماذج.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>عنوان URL للخادم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The address of your llama-server instance.</source>
        <translation>عنوان نسخة llama-server الخاصة بك.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API Key</source>
        <translation>مفتاح API</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only needed if the llama-server was started with an API key.</source>
        <translation>مطلوب فقط إذا شُغّل llama-server بمفتاح API.</translation>
    </message>
</context>
<context>
    <name>DMenuSection</name>
    <message>
        <location filename="../src/ui/views/dmenu-model.cpp" line="+122"/>
        <source>Select entry</source>
        <translation>اختيار العنصر</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Select entry (index)</source>
        <translation>اختيار العنصر (الفهرس)</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Pass search text</source>
        <translation>تمرير نص البحث</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select and copy entry</source>
        <translation>اختيار العنصر ونسخه</translation>
    </message>
</context>
<context>
    <name>DMenuView</name>
    <message>
        <location filename="../src/ui/qml/views/DMenuView.qml" line="+81"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Path</source>
        <translation>المسار</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Type</source>
        <translation>النوع</translation>
    </message>
</context>
<context>
    <name>DMenuViewHost</name>
    <message>
        <location filename="../src/ui/views/dmenu-view-host.cpp" line="+36"/>
        <source>Search entries...</source>
        <translation>البحث في العناصر...</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>Pass search text</source>
        <translation>تمرير نص البحث</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Pass and copy search text</source>
        <translation>تمرير نص البحث ونسخه</translation>
    </message>
</context>
<context>
    <name>DetailListView</name>
    <message>
        <location filename="../src/ui/qml/views/DetailListView.qml" line="+32"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>DeveloperExtension</name>
    <message>
        <location filename="../src/builtins/developer/developer-extension.hpp" line="+12"/>
        <source>Developer</source>
        <translation>المطوّر</translation>
    </message>
</context>
<context>
    <name>DictationExtension</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+14"/>
        <source>Dictation</source>
        <translation>الإملاء الصوتي</translation>
    </message>
</context>
<context>
    <name>DictationHistoryCommand</name>
    <message>
        <location line="-49"/>
        <source>Dictation History</source>
        <translation>سجل الإملاء الصوتي</translation>
    </message>
</context>
<context>
    <name>DictationHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-history-view-host.hpp" line="+33"/>
        <source>Search dictations...</source>
        <translation>البحث في الإملاءات...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No dictations yet</source>
        <translation>لا توجد إملاءات بعد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Everything you dictate shows up here.</source>
        <translation>يظهر هنا كل ما تمليه.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Dictated at</source>
        <translation>وقت الإملاء</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Duration</source>
        <translation>المدة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Words</source>
        <translation>الكلمات</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Language</source>
        <translation>اللغة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Auto-detected</source>
        <translation>مُكتشَفة تلقائيًا</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Style</source>
        <translation>النمط</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Snippet</source>
        <translation>مقتطف</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Original</source>
        <translation>نسخ النص الأصلي</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove Dictation</source>
        <translation>إزالة الإملاء</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove dictation</source>
        <translation>تعذّرت إزالة الإملاء</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Remove All Dictations</source>
        <translation>إزالة كل الإملاءات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Remove all dictations?</source>
        <translation>إزالة كل الإملاءات؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your whole dictation history will be lost forever.</source>
        <translation>سيُحذف سجل الإملاء الصوتي بالكامل نهائيًا.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all</source>
        <translation>إزالة الكل</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dictation history cleared</source>
        <translation>تم مسح سجل الإملاء الصوتي</translation>
    </message>
</context>
<context>
    <name>DictationSession</name>
    <message>
        <location filename="../src/services/dictation/dictation-session.cpp" line="+34"/>
        <source>Used original text</source>
        <translation>استُخدم النص الأصلي</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cancel dictation</source>
        <translation>إلغاء الإملاء الصوتي</translation>
    </message>
</context>
<context>
    <name>DictationStyleFormView</name>
    <message>
        <location filename="../src/ui/qml/views/DictationStyleFormView.qml" line="+29"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clean up</source>
        <translation>تنقيح</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Instructions</source>
        <translation>التعليمات</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Fix grammar and remove filler words. Keep my wording.</source>
        <translation>صحّح القواعد وأزل الكلمات الحشوية، مع الإبقاء على صياغتي.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Model</source>
        <translation>النموذج</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Applications</source>
        <translation>التطبيقات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Used when you finish dictating in one of these apps.</source>
        <translation>يُستخدم عند إنهاء الإملاء في أحد هذه التطبيقات.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>+ Add app…</source>
        <translation>+ إضافة تطبيق…</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Used in apps that have no style of their own.</source>
        <translation>يُستخدم في التطبيقات التي ليس لها نمط خاص بها.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Use as default</source>
        <translation>تعيين كافتراضي</translation>
    </message>
</context>
<context>
    <name>DictationStyleFormViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/style-form-view-host.cpp" line="+33"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>تعديل &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create Dictation Style</source>
        <translation>إنشاء نمط إملاء صوتي</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Save Style</source>
        <translation>حفظ النمط</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Create Style</source>
        <translation>إنشاء النمط</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>%1 already uses %2</source>
        <translation>%1 يستخدم %2 بالفعل</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Enter a name</source>
        <translation>أدخل اسمًا</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Another style has this name</source>
        <translation>يوجد نمط آخر بهذا الاسم</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Describe how to rewrite the text</source>
        <translation>صف كيفية إعادة صياغة النص</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose a model</source>
        <translation>اختر نموذجًا</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Failed to save style</source>
        <translation>تعذّر حفظ النمط</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Style saved</source>
        <translation>تم حفظ النمط</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Style created</source>
        <translation>تم إنشاء النمط</translation>
    </message>
</context>
<context>
    <name>DictationStylesCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+22"/>
        <source>Manage Dictation Styles</source>
        <translation>إدارة أنماط الإملاء الصوتي</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Have AI rewrite what you dictate, with a different style for each app.</source>
        <translation>إعادة صياغة ما تمليه بالذكاء الاصطناعي، بنمط مختلف لكل تطبيق.</translation>
    </message>
</context>
<context>
    <name>DictationStylesViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/styles-view-host.cpp" line="+28"/>
        <source>Set up an AI provider</source>
        <translation>إعداد مزوّد ذكاء اصطناعي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation styles need a language model to rewrite your text. Add an AI provider in the settings.</source>
        <translation>تحتاج أنماط الإملاء الصوتي إلى نموذج لغوي لإعادة صياغة النص. أضف مزوّد ذكاء اصطناعي في الإعدادات.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open AI Settings</source>
        <translation>فتح إعدادات الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Search styles...</source>
        <translation>البحث في الأنماط...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No styles yet</source>
        <translation>لا توجد أنماط بعد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a style to have AI rewrite what you dictate.</source>
        <translation>أنشئ نمطًا ليعيد الذكاء الاصطناعي صياغة ما تمليه.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Model unavailable</source>
        <translation>النموذج غير متاح</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Default</source>
        <translation>افتراضي</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Not in use</source>
        <translation>غير مستخدم</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Model</source>
        <translation>النموذج</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Unavailable</source>
        <translation>غير متاح</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Applications</source>
        <translation>التطبيقات</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Edit Style</source>
        <translation>تعديل النمط</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+34"/>
        <source>Create Style</source>
        <translation>إنشاء نمط</translation>
    </message>
    <message>
        <location line="-28"/>
        <source>Stop Using as Default</source>
        <translation>إلغاء التعيين كافتراضي</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Use as Default</source>
        <translation>تعيين كافتراضي</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete Style</source>
        <translation>حذف النمط</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Delete &quot;%1&quot;?</source>
        <translation>حذف &quot;%1&quot;؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation will no longer use this style.</source>
        <translation>لن يستخدم الإملاء الصوتي هذا النمط بعد الآن.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>حذف</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to delete style</source>
        <translation>تعذّر حذف النمط</translation>
    </message>
    <message>
        <location filename="../src/builtins/dictation/styles-view-host.hpp" line="+39"/>
        <source>Styles ({count})</source>
        <translation>الأنماط ({count})</translation>
    </message>
</context>
<context>
    <name>DisableApplication</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="+8"/>
        <source>Disable item</source>
        <translation>تعطيل العنصر</translation>
    </message>
</context>
<context>
    <name>DisableItemAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="+111"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You will need to go in the settings to manually re-enable it.</source>
        <translation>ستحتاج إلى الانتقال إلى الإعدادات لإعادة تفعيله يدويًا.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Disable</source>
        <translation>تعطيل</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Item disabled</source>
        <translation>تم تعطيل العنصر</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to disable</source>
        <translation>تعذّر التعطيل</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Disable item</source>
        <translation>تعطيل العنصر</translation>
    </message>
</context>
<context>
    <name>DismissNewsAction</name>
    <message>
        <location filename="../src/services/news/news-service.cpp" line="+34"/>
        <source>Dismiss</source>
        <translation>تجاهل</translation>
    </message>
</context>
<context>
    <name>DocumentFindBar</name>
    <message>
        <location filename="../src/ui/qml/document/DocumentFindBar.qml" line="+10"/>
        <source>Find in document…</source>
        <translation>البحث في المستند…</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>%1 / %2</source>
        <translation>%1 / %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No matches</source>
        <translation>لا توجد تطابقات</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Previous match</source>
        <translation>التطابق السابق</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Next match</source>
        <translation>التطابق التالي</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close find</source>
        <translation>إغلاق البحث</translation>
    </message>
</context>
<context>
    <name>DocumentSelectionMenu</name>
    <message>
        <location filename="../src/ui/qml/document/DocumentSelectionMenu.qml" line="+10"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select All</source>
        <translation>تحديد الكل</translation>
    </message>
</context>
<context>
    <name>DuplicateShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-26"/>
        <source>Duplicate link</source>
        <translation>تكرار الرابط</translation>
    </message>
</context>
<context>
    <name>EditAppleShortcutAction</name>
    <message>
        <location filename="../src/root-search/apple-shortcuts/apple-shortcut-root-provider.cpp" line="-75"/>
        <source>Edit in Shortcuts</source>
        <translation>تعديل في الاختصارات</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed to open shortcut</source>
        <translation>تعذّر فتح الاختصار</translation>
    </message>
</context>
<context>
    <name>EditClipboardKeywordsAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+106"/>
        <source>Additional keywords that will be used to index this selection.</source>
        <translation>كلمات مفتاحية إضافية تُستخدم لفهرسة هذا العنصر.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit keywords</source>
        <translation>تعديل الكلمات المفتاحية</translation>
    </message>
</context>
<context>
    <name>EditEmojiKeywordsAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+35"/>
        <source>Additional keywords that will be used to index this glyph</source>
        <translation>كلمات مفتاحية إضافية تُستخدم لفهرسة هذا الرمز</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Edit keyword</source>
        <translation>تعديل الكلمة المفتاحية</translation>
    </message>
</context>
<context>
    <name>EditKeywordsFormView</name>
    <message>
        <location filename="../src/ui/qml/views/EditKeywordsFormView.qml" line="+20"/>
        <source>Keywords</source>
        <translation>الكلمات المفتاحية</translation>
    </message>
</context>
<context>
    <name>EditKeywordsViewHost</name>
    <message>
        <location filename="../src/ui/views/edit-keywords-view-host.cpp" line="+26"/>
        <source>Submit</source>
        <translation>إرسال</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Keywords edited</source>
        <translation>تم تعديل الكلمات المفتاحية</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to edit keywords</source>
        <translation>تعذّر تعديل الكلمات المفتاحية</translation>
    </message>
</context>
<context>
    <name>EditNoteTagsAction</name>
    <message>
        <location filename="../src/builtins/notes/notes-tags.hpp" line="+122"/>
        <source>Edit Tags…</source>
        <translation>تعديل الوسوم…</translation>
    </message>
</context>
<context>
    <name>EditShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-41"/>
        <source>Edit shortcut</source>
        <translation>تعديل الاختصار</translation>
    </message>
</context>
<context>
    <name>EmojiGridModel</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+262"/>
        <source>Pinned</source>
        <translation>مثبّتة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recently used</source>
        <translation>المستخدمة مؤخرًا</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.hpp" line="+68"/>
        <source>Search for emojis and symbols...</source>
        <translation>البحث عن الرموز التعبيرية والرموز...</translation>
    </message>
</context>
<context>
    <name>EmojiGridViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-view-host.hpp" line="+60"/>
        <source>All</source>
        <translation>الكل</translation>
    </message>
</context>
<context>
    <name>EmojiPreferences</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-preferences.hpp" line="+29"/>
        <source>Default Action</source>
        <translation>الإجراء الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default action to perform on pressing return. Paste is only available if your environment supports it.</source>
        <translation>الإجراء الافتراضي عند الضغط على Enter. لا يتوفر اللصق إلا إذا كانت بيئتك تدعمه.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste</source>
        <translation>لصق</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Skin tone</source>
        <translation>لون البشرة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skin tone to use for relevant emojis.</source>
        <translation>لون البشرة المستخدم في الرموز التعبيرية التي تدعمه.</translation>
    </message>
</context>
<context>
    <name>EmptyView</name>
    <message>
        <location filename="../src/ui/qml/views/EmptyView.qml" line="+9"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>EnabledFallbackSection</name>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-model.cpp" line="-22"/>
        <source>Disable fallback</source>
        <translation>تعطيل الأمر الاحتياطي</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-model.hpp" line="-19"/>
        <source>Enabled</source>
        <translation>مفعّلة</translation>
    </message>
</context>
<context>
    <name>Expansion</name>
    <message>
        <location filename="../src/services/snippet/snippet-db.hpp" line="+32"/>
        <source>Keyword cannot be empty</source>
        <translation>لا يمكن ترك الكلمة المفتاحية فارغة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keyword exceeds maximum length of %1</source>
        <translation>تتجاوز الكلمة المفتاحية الحد الأقصى للطول وهو %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Keyword must only contain printable ASCII characters (no spaces)</source>
        <translation>يجب أن تحتوي الكلمة المفتاحية على أحرف ASCII قابلة للطباعة فقط (دون مسافات)</translation>
    </message>
</context>
<context>
    <name>ExtensionBoilerplateGenerator</name>
    <message>
        <location filename="../src/services/extension-boilerplate-generator/extension-boilerplate-generator.cpp" line="+32"/>
        <source>Simple List</source>
        <translation>قائمة بسيطة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>List with Detail</source>
        <translation>قائمة مع تفاصيل</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Controlled List</source>
        <translation>قائمة متحكَّم بها</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Simple Detail</source>
        <translation>تفاصيل بسيطة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No View</source>
        <translation>بلا واجهة</translation>
    </message>
</context>
<context>
    <name>ExtensionCommandRuntime</name>
    <message>
        <location filename="../src/extension/extension-command-runtime.cpp" line="+61"/>
        <source>The command timed out.</source>
        <translation>انتهت مهلة الأمر.</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Set the &quot;%1&quot; preference in extension settings first.</source>
        <translation>اضبط التفضيل &quot;%1&quot; في إعدادات الإضافة أولًا.</translation>
    </message>
</context>
<context>
    <name>ExtensionErrorViewHost</name>
    <message>
        <location filename="../src/extension/views/extension-error-view-host.cpp" line="+7"/>
        <source># Extension crashed 💥!

This extension threw an uncaught exception and crashed as a result.

Find the full stacktrace below. You can also directly copy it from the action menu.

```
%1
```</source>
        <translation># تعطّلت الإضافة 💥!

أطلقت هذه الإضافة استثناءً لم تتم معالجته فتعطّلت نتيجةً لذلك.

ستجد تتبّع المكدّس الكامل أدناه. يمكنك أيضًا نسخه مباشرةً من قائمة الإجراءات.

```
%1
```</translation>
    </message>
</context>
<context>
    <name>ExtensionFormModel</name>
    <message>
        <location filename="../src/extension/views/extension-form-model.cpp" line="+230"/>
        <source>One or more fields have errors</source>
        <translation>يحتوي حقل واحد أو أكثر على أخطاء</translation>
    </message>
</context>
<context>
    <name>ExtensionGridModel</name>
    <message>
        <location filename="../src/extension/views/extension-grid-model.cpp" line="+280"/>
        <source>Search...</source>
        <translation>بحث...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>ExtensionGridView</name>
    <message>
        <location filename="../src/ui/qml/views/ExtensionGridView.qml" line="+11"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>ExtensionListModel</name>
    <message>
        <location filename="../src/extension/views/extension-list-model.cpp" line="+247"/>
        <source>Search...</source>
        <translation>بحث...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>ExtensionSettingsModel</name>
    <message>
        <location filename="../src/ui/settings/extension-settings-model.cpp" line="+530"/>
        <source>Ask every time</source>
        <translation>السؤال في كل مرة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always allow</source>
        <translation>السماح دائمًا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Disabled</source>
        <translation>معطّلة</translation>
    </message>
</context>
<context>
    <name>ExtensionSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/ExtensionSettingsPage.qml" line="+165"/>
        <source>Description</source>
        <translation>الوصف</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Preferences</source>
        <translation>التفضيلات</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Commands</source>
        <translation>الأوامر</translation>
    </message>
    <message>
        <location line="+118"/>
        <source>Shortcut</source>
        <translation>اختصار</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Add Alias</source>
        <translation>إضافة اسم مستعار</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>Tools</source>
        <translation>الأدوات</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI tools are turned off in the AI extension settings. Your choices below are kept.</source>
        <translation>أدوات الذكاء الاصطناعي متوقفة في إعدادات إضافة الذكاء الاصطناعي. سيُحتفظ باختياراتك أدناه.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Nothing to configure</source>
        <translation>لا يوجد ما يمكن ضبطه</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Commands and preferences will show up here once available.</source>
        <translation>ستظهر الأوامر والتفضيلات هنا عند توفرها.</translation>
    </message>
</context>
<context>
    <name>ExtensionTool</name>
    <message>
        <location filename="../src/extension/extension-tool.cpp" line="+49"/>
        <source>Extension tools are not available.</source>
        <translation>أدوات الإضافات غير متاحة.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>The tool was cancelled.</source>
        <translation>أُلغي تنفيذ الأداة.</translation>
    </message>
</context>
<context>
    <name>ExtensionView</name>
    <message>
        <location filename="../src/ui/qml/views/ExtensionView.qml" line="+114"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>FileExtension</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="+107"/>
        <source>System files</source>
        <translation>ملفات النظام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Integrate with system files</source>
        <translation>التكامل مع ملفات النظام</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Search Files</source>
        <translation>البحث في الملفات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find files on your computer by name.</source>
        <translation>العثور على الملفات في حاسوبك بالاسم.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Read File</source>
        <translation>قراءة ملف</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the content of a text file.</source>
        <translation>قراءة محتوى ملف نصي.</translation>
    </message>
</context>
<context>
    <name>FilePickerDialog</name>
    <message>
        <location filename="../src/ui/qml/controls/FilePickerDialog.qml" line="+46"/>
        <source>Select files</source>
        <translation>اختيار ملفات</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Select a file</source>
        <translation>اختيار ملف</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+7"/>
        <source>Select</source>
        <translation>اختيار</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Select a directory</source>
        <translation>اختيار مجلد</translation>
    </message>
</context>
<context>
    <name>FilePreferences</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="-69"/>
        <source>Enabled</source>
        <translation>مفعّل</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Whether to run the file indexer in the background. When turned off, the indexer process is stopped entirely and file search becomes unavailable until it is turned back on.</source>
        <translation>تشغيل مفهرس الملفات في الخلفية. عند إيقافه، تتوقف عملية المفهرس تمامًا ويصبح البحث في الملفات غير متاح إلى أن يُعاد تشغيله.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Search paths</source>
        <translation>مسارات البحث</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Directories that Vicinae will search</source>
        <translation>المجلدات التي سيبحث فيها Vicinae</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Excluded search paths</source>
        <translation>مسارات البحث المستثناة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Directories to exclude from file indexing</source>
        <translation>المجلدات المستثناة من فهرسة الملفات</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Search backend</source>
        <translation>محرّك البحث</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Automatic uses Everything when it is running and falls back to Windows Search otherwise.</source>
        <translation>يستخدم الوضع التلقائي Everything عندما يكون قيد التشغيل، وإلا فيعود إلى Windows Search.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Automatic</source>
        <translation>تلقائي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows Search</source>
        <translation>Windows Search</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Everything</source>
        <translation>Everything</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Everything instance</source>
        <translation>نسخة Everything</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name of the Everything instance to connect to. Leave empty for the default instance, the Everything 1.5 alpha runs as &quot;1.5a&quot;.</source>
        <translation>اسم نسخة Everything المراد الاتصال بها. اتركه فارغًا لاستخدام النسخة الافتراضية، علمًا بأن إصدار Everything 1.5 alpha يعمل باسم &quot;1.5a&quot;.</translation>
    </message>
</context>
<context>
    <name>FilePreview</name>
    <message>
        <location filename="../src/ui/qml/detail/FilePreview.qml" line="+37"/>
        <source>Preview not available for this file type</source>
        <translation>المعاينة غير متاحة لهذا النوع من الملفات</translation>
    </message>
</context>
<context>
    <name>FocusWindowAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="-17"/>
        <source>Focus window</source>
        <translation>التركيز على النافذة</translation>
    </message>
</context>
<context>
    <name>FontBrowserViewHost</name>
    <message>
        <location filename="../src/builtins/font/font-browser-view-host.hpp" line="+55"/>
        <source>All</source>
        <translation>الكل</translation>
    </message>
</context>
<context>
    <name>FontExtension</name>
    <message>
        <location filename="../src/builtins/font/font-extension.hpp" line="+9"/>
        <source>Font</source>
        <translation>خط</translation>
    </message>
</context>
<context>
    <name>FontGridModel</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="+152"/>
        <source>All Fonts (%1)</source>
        <translation>جميع الخطوط (%1)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Results (%1)</source>
        <translation>النتائج (%1)</translation>
    </message>
    <message>
        <location filename="../src/builtins/font/font-grid-model.hpp" line="+53"/>
        <source>Search fonts...</source>
        <translation>البحث في الخطوط...</translation>
    </message>
</context>
<context>
    <name>Footer</name>
    <message>
        <location filename="../src/ui/qml/launcher/Footer.qml" line="+62"/>
        <source>Actions</source>
        <translation>الإجراءات</translation>
    </message>
</context>
<context>
    <name>ForceQuitAppAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+96"/>
        <source>Force Quit Application</source>
        <translation>فرض إنهاء التطبيق</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to force quit %1</source>
        <translation>تعذّر فرض إنهاء %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Force quit %1</source>
        <translation>فرض إنهاء %1</translation>
    </message>
</context>
<context>
    <name>ForgetTelemetryCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+178"/>
        <source>Forget Past Vicinae Telemetry</source>
        <translation>نسيان بيانات القياس السابقة لـ Vicinae</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Asks the vicinae server to anonymize telemetry data that was sent with your vicinae instance ID attached. The ID is only linked to your vicinae install, which has no direct relationship with your system.</source>
        <translation>يطلب من خادم Vicinae إخفاء هوية بيانات القياس التي أُرسلت مرفقةً بمعرّف نسخة Vicinae الخاصة بك. هذا المعرّف مرتبط بتثبيت Vicinae فقط، ولا علاقة مباشرة له بنظامك.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Processing...</source>
        <translation>جارٍ المعالجة...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Past telemetry was successfully detached from your vicinae user ID.</source>
        <translation>فُصلت بيانات القياس السابقة عن معرّف مستخدم Vicinae الخاص بك بنجاح.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to forget past telemetry data</source>
        <translation>تعذّر نسيان بيانات القياس السابقة</translation>
    </message>
</context>
<context>
    <name>FormAppSelector</name>
    <message>
        <location filename="../src/ui/qml/form/FormAppSelector.qml" line="+15"/>
        <source>+ Restrict to app…</source>
        <translation>+ تقييد بتطبيق…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All applications</source>
        <translation>جميع التطبيقات</translation>
    </message>
    <message>
        <location line="+98"/>
        <source>Remove</source>
        <translation>إزالة</translation>
    </message>
</context>
<context>
    <name>FormFilePicker</name>
    <message>
        <location filename="../src/ui/qml/form/FormFilePicker.qml" line="+26"/>
        <location line="+72"/>
        <source>No directory selected</source>
        <translation>لم يُحدَّد أي مجلد</translation>
    </message>
    <message>
        <location line="-72"/>
        <location line="+72"/>
        <source>No file selected</source>
        <translation>لم يُحدَّد أي ملف</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+124"/>
        <source>Remove</source>
        <translation>إزالة</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>+ Add folder…</source>
        <translation>+ إضافة مجلد…</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>+ Add file…</source>
        <translation>+ إضافة ملف…</translation>
    </message>
</context>
<context>
    <name>FormPasswordInput</name>
    <message>
        <location filename="../src/ui/qml/form/FormPasswordInput.qml" line="+98"/>
        <source>Hide password</source>
        <translation>إخفاء كلمة المرور</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show password</source>
        <translation>إظهار كلمة المرور</translation>
    </message>
</context>
<context>
    <name>GeneralSettingsModel</name>
    <message>
        <location filename="../src/ui/settings/general-settings-model.cpp" line="+205"/>
        <location line="+12"/>
        <source>Automatic</source>
        <translation>تلقائي</translation>
    </message>
    <message>
        <location line="-10"/>
        <location line="+15"/>
        <source>None</source>
        <translation>بلا</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+14"/>
        <source>Blurred</source>
        <translation>ضبابي</translation>
    </message>
    <message>
        <location line="-12"/>
        <location line="+12"/>
        <source>Liquid Glass</source>
        <translation>Liquid Glass</translation>
    </message>
    <message>
        <location line="-11"/>
        <source>Window material</source>
        <translation>تأثير خلفية النافذة</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Themes</source>
        <translation>السمات</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Fonts</source>
        <translation>الخطوط</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Icon Themes</source>
        <translation>سمات الأيقونات</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Favicon Services</source>
        <translation>خدمات أيقونات المواقع</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+10"/>
        <source>Default</source>
        <translation>افتراضي</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Keybinding Schemes</source>
        <translation>أنماط الاختصارات</translation>
    </message>
    <message>
        <location line="+48"/>
        <location line="+10"/>
        <source>System default</source>
        <translation>الافتراضي للنظام</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Languages</source>
        <translation>اللغات</translation>
    </message>
    <message numerus="yes">
        <location line="+27"/>
        <source>After %n seconds</source>
        <translation>
            <numerusform>فورًا</numerusform>
            <numerusform>بعد ثانية واحدة</numerusform>
            <numerusform>بعد ثانيتين</numerusform>
            <numerusform>بعد %n ثوانٍ</numerusform>
            <numerusform>بعد %n ثانية</numerusform>
            <numerusform>بعد %n ثانية</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+9"/>
        <source>Immediately</source>
        <translation>فورًا</translation>
    </message>
    <message>
        <location line="-5"/>
        <location line="+7"/>
        <source>Never</source>
        <translation>أبدًا</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Pop to root</source>
        <translation>العودة إلى الشاشة الرئيسية</translation>
    </message>
</context>
<context>
    <name>GeneralSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/GeneralSettingsPage.qml" line="+35"/>
        <source>Behavior</source>
        <translation>السلوك</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Launcher hotkey</source>
        <translation>اختصار المشغّل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Global shortcut to toggle the Vicinae launcher.</source>
        <translation>اختصار عام لإظهار مشغّل Vicinae وإخفائه.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Close on focus loss</source>
        <translation>الإغلاق عند فقدان التركيز</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Close on Escape</source>
        <translation>الإغلاق بزر Esc</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pressing Escape closes the launcher instead of navigating one view back.</source>
        <translation>يؤدي الضغط على Esc إلى إغلاق المشغّل بدلًا من الرجوع إلى الواجهة السابقة.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Pop to root search</source>
        <translation>العودة إلى البحث الرئيسي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How long the launcher must stay closed before it resets to root search.</source>
        <translation>المدة التي يجب أن يبقى فيها المشغّل مغلقًا قبل أن يعود إلى البحث الرئيسي.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+7"/>
        <source>Language</source>
        <translation>اللغة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Requires restarting Vicinae to take effect.</source>
        <translation>يتطلب إعادة تشغيل Vicinae ليسري مفعوله.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Privacy</source>
        <translation>الخصوصية</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Basic usage statistics</source>
        <translation>إحصاءات الاستخدام الأساسية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send basic system and vicinae installation information on startup to help improve Vicinae.</source>
        <translation>إرسال معلومات أساسية عن النظام وتثبيت Vicinae عند بدء التشغيل للمساعدة في تحسين Vicinae.</translation>
    </message>
</context>
<context>
    <name>GenericGridView</name>
    <message>
        <location filename="../src/ui/qml/views/GenericGridView.qml" line="+29"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>GenericListView</name>
    <message>
        <location filename="../src/ui/qml/views/GenericListView.qml" line="+26"/>
        <source>No results</source>
        <translation>لا توجد نتائج</translation>
    </message>
</context>
<context>
    <name>Gnome::Workspace</name>
    <message>
        <location filename="../src/services/window-manager/gnome/gnome-workspace.cpp" line="+18"/>
        <source>Workspace %1</source>
        <translation>مساحة العمل %1</translation>
    </message>
</context>
<context>
    <name>GroqFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-83"/>
        <source>API Key</source>
        <translation>مفتاح API</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your OpenRouter API key. You can create one in your OpenRouter settings.</source>
        <translation>مفتاح API الخاص بك في OpenRouter. يمكنك إنشاء واحد من إعدادات OpenRouter.</translation>
    </message>
</context>
<context>
    <name>HeadlessCommandRunner</name>
    <message>
        <location filename="../src/extension/headless-command-runner.cpp" line="+12"/>
        <source>The extension runtime is not running.</source>
        <translation>بيئة تشغيل الإضافات لا تعمل.</translation>
    </message>
</context>
<context>
    <name>HibernateCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+125"/>
        <source>Hibernate System</source>
        <translation>إسبات النظام</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Suspend the system to disk. This turns off the system completely and saves its state on disk, to be restored on next boot.</source>
        <translation>تعليق النظام إلى القرص. يؤدي ذلك إلى إيقاف تشغيل النظام كليًا مع حفظ حالته على القرص لاستعادتها عند الإقلاع التالي.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>System can&apos;t hibernate</source>
        <translation>لا يمكن للنظام الدخول في الإسبات</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to hibernate</source>
        <translation>تعذّر الإسبات</translation>
    </message>
</context>
<context>
    <name>HudWindow</name>
    <message>
        <location filename="../src/ui/qml/hud/HudWindow.qml" line="+31"/>
        <source>Dictation</source>
        <translation>الإملاء الصوتي</translation>
    </message>
    <message>
        <location line="+142"/>
        <source>Stop and transcribe</source>
        <translation>إيقاف وتفريغ</translation>
    </message>
    <message>
        <location line="+76"/>
        <source>Rewriting</source>
        <translation>جارٍ إعادة الصياغة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Transcribing</source>
        <translation>جارٍ التفريغ</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Dismiss</source>
        <translation>تجاهل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cancel dictation</source>
        <translation>إلغاء الإملاء الصوتي</translation>
    </message>
</context>
<context>
    <name>IconBrowserCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+26"/>
        <source>Search Builtin Icons</source>
        <translation>البحث في الأيقونات المضمّنة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search Vicinae builtin set of icons</source>
        <translation>البحث في مجموعة أيقونات Vicinae المضمّنة</translation>
    </message>
</context>
<context>
    <name>ImageViewer</name>
    <message>
        <location filename="../src/ui/qml/detail/ImageViewer.qml" line="+130"/>
        <source>Image unavailable</source>
        <translation>الصورة غير متاحة</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>%1 / %2</source>
        <translation>%1 / %2</translation>
    </message>
</context>
<context>
    <name>InspectLocalStorage</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+13"/>
        <source>Inspect Local Storage</source>
        <translation>فحص التخزين المحلي</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Browse data stored in Vicinae&apos;s local storage. This includes data stored for builtin extensions as well as third-party extensions making use of the LocalStorage API.</source>
        <translation>تصفّح البيانات المخزّنة في التخزين المحلي لـ Vicinae. يشمل ذلك البيانات المخزّنة للإضافات المضمّنة، وكذلك إضافات الجهات الخارجية التي تستخدم واجهة LocalStorage البرمجية.</translation>
    </message>
</context>
<context>
    <name>InstallExtensionAction</name>
    <message>
        <location filename="../src/actions/extension-actions.cpp" line="+15"/>
        <source>Downloading extension...</source>
        <translation>جارٍ تنزيل الإضافة...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to download extension</source>
        <translation>تعذّر تنزيل الإضافة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to extract extension archive</source>
        <translation>تعذّر استخراج أرشيف الإضافة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Extension installed</source>
        <translation>ثُبّتت الإضافة</translation>
    </message>
    <message>
        <location filename="../src/actions/extension-actions.hpp" line="+28"/>
        <source>Install extension</source>
        <translation>تثبيت الإضافة</translation>
    </message>
</context>
<context>
    <name>InstallUpdateAction</name>
    <message>
        <location filename="../src/services/update/update-service.cpp" line="+190"/>
        <source>Install Update</source>
        <translation>تثبيت التحديث</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>An update is already in progress</source>
        <translation>هناك تحديث قيد التنفيذ بالفعل</translation>
    </message>
</context>
<context>
    <name>InstalledExtensionsSection</name>
    <message>
        <location filename="../src/builtins/vicinae/installed-extensions-model.cpp" line="+38"/>
        <source>Local</source>
        <translation>محلية</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Name</source>
        <translation>نسخ الاسم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy ID</source>
        <translation>نسخ المعرّف</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Path</source>
        <translation>نسخ المسار</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Author</source>
        <translation>نسخ اسم المؤلف</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/installed-extensions-model.hpp" line="+18"/>
        <source>Installed Extensions ({count})</source>
        <translation>الإضافات المثبّتة ({count})</translation>
    </message>
</context>
<context>
    <name>InstalledExtensionsViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/installed-extensions-view-host.cpp" line="+12"/>
        <source>Search extensions...</source>
        <translation>البحث في الإضافات...</translation>
    </message>
</context>
<context>
    <name>InternalExtension</name>
    <message>
        <location filename="../src/builtins/internal/internal-extension.hpp" line="+12"/>
        <location line="+1"/>
        <source>Internal Commands</source>
        <translation>الأوامر الداخلية</translation>
    </message>
</context>
<context>
    <name>KdeSettingsRootItem</name>
    <message>
        <location filename="../src/root-search/kde-settings/kde-settings-root-provider.cpp" line="+13"/>
        <location line="+9"/>
        <source>KDE Settings</source>
        <translation>إعدادات KDE</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where</source>
        <translation>الموقع</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open in System Settings</source>
        <translation>فتح في إعدادات النظام</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Module ID</source>
        <translation>نسخ معرّف الوحدة</translation>
    </message>
</context>
<context>
    <name>KdeSettingsRootProvider</name>
    <message>
        <location line="+17"/>
        <source>KDE Settings</source>
        <translation>إعدادات KDE</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Modules of the KDE System Settings application.</source>
        <translation>وحدات تطبيق إعدادات نظام KDE.</translation>
    </message>
</context>
<context>
    <name>KeyboardBridge</name>
    <message>
        <location filename="../src/ui/bridges/keyboard-bridge.hpp" line="+60"/>
        <source>Modifier required</source>
        <translation>يلزم مفتاح تعديل</translation>
    </message>
</context>
<context>
    <name>LauncherStatusBarMacOS</name>
    <message>
        <location filename="../src/ui/qml/launcher/LauncherStatusBarMacOS.qml" line="+23"/>
        <location line="+5"/>
        <source>Vicinae menu</source>
        <translation>قائمة Vicinae</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Vicinae actions</source>
        <translation>إجراءات Vicinae</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Actions</source>
        <translation>الإجراءات</translation>
    </message>
</context>
<context>
    <name>LauncherWindow</name>
    <message>
        <location filename="../src/ui/qml/launcher/LauncherWindow.qml" line="+52"/>
        <source>Vicinae Launcher</source>
        <translation>مشغّل Vicinae</translation>
    </message>
    <message>
        <location filename="../src/ui/windows/launcher-window.cpp" line="+939"/>
        <source>Open Settings</source>
        <translation>فتح الإعدادات</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keyboard Shortcuts</source>
        <translation>اختصارات لوحة المفاتيح</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Extension Store</source>
        <translation>Extension Store</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Documentation</source>
        <translation>التوثيق</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+5"/>
        <source>Opened in browser</source>
        <translation>فُتح في المتصفح</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Report a Bug</source>
        <translation>الإبلاغ عن خطأ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>About Vicinae</source>
        <translation>حول Vicinae</translation>
    </message>
</context>
<context>
    <name>LemonadeFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+113"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>طريقة عرض هذا الخادم في قوائم النماذج.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>عنوان URL للخادم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The address of your audio.cpp server.</source>
        <translation>عنوان خادم audio.cpp الخاص بك.</translation>
    </message>
</context>
<context>
    <name>LlamaCppFields</name>
    <message>
        <location line="-27"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>طريقة عرض هذا الخادم في قوائم النماذج.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>عنوان URL للخادم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The address of your Lemonade server.</source>
        <translation>عنوان خادم Lemonade الخاص بك.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API Key</source>
        <translation>مفتاح API</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only needed if the server was started with an API key.</source>
        <translation>مطلوب فقط إذا شُغّل الخادم بمفتاح API.</translation>
    </message>
</context>
<context>
    <name>LocalStorageItemSection</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.cpp" line="+31"/>
        <source>Show value</source>
        <translation>إظهار القيمة</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.hpp" line="+19"/>
        <source>Items ({count})</source>
        <translation>العناصر ({count})</translation>
    </message>
</context>
<context>
    <name>LocalStorageItemViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-view-host.cpp" line="+26"/>
        <source>Search items...</source>
        <translation>البحث في العناصر...</translation>
    </message>
</context>
<context>
    <name>LocalStorageNamespaceSection</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.cpp" line="-16"/>
        <source>Browse namespace</source>
        <translation>تصفّح مساحة الأسماء</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.hpp" line="-11"/>
        <source>Namespaces ({count})</source>
        <translation>مساحات الأسماء ({count})</translation>
    </message>
</context>
<context>
    <name>LocalStorageViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-view-host.cpp" line="-18"/>
        <source>Search namespaces...</source>
        <translation>البحث في مساحات الأسماء...</translation>
    </message>
</context>
<context>
    <name>LockCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-48"/>
        <source>Lock Session</source>
        <translation>قفل الجلسة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lock the current user session</source>
        <translation>قفل جلسة المستخدم الحالية</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System can&apos;t lock</source>
        <translation>لا يمكن للنظام القفل</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to lock</source>
        <translation>تعذّر القفل</translation>
    </message>
</context>
<context>
    <name>LogOutCommand</name>
    <message>
        <location line="+176"/>
        <source>Log Out</source>
        <translation>تسجيل الخروج</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Terminate the current user session. If you simply want to lock your session you should use &apos;Lock Session&apos; instead.</source>
        <translation>إنهاء جلسة المستخدم الحالية. إن كنت تريد قفل الجلسة فقط، فاستخدم &apos;قفل الجلسة&apos; بدلًا من ذلك.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>System can&apos;t logout</source>
        <translation>لا يمكن تسجيل الخروج على هذا النظام</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to log out</source>
        <translation>تعذّر تسجيل الخروج</translation>
    </message>
</context>
<context>
    <name>LongTextPreferenceDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/LongTextPreferenceDialog.qml" line="+59"/>
        <source>%1 characters. Long text is sent with every message and costs more.</source>
        <translation>عدد الأحرف: %1. يُرسَل النص الطويل مع كل رسالة وتزداد تكلفته.</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n character(s)</source>
        <translation>
            <numerusform>لا أحرف</numerusform>
            <numerusform>حرف واحد</numerusform>
            <numerusform>حرفان</numerusform>
            <numerusform>%n أحرف</numerusform>
            <numerusform>%n حرفًا</numerusform>
            <numerusform>%n حرف</numerusform>
        </translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Save</source>
        <translation>حفظ</translation>
    </message>
</context>
<context>
    <name>MacOSChatToolbar</name>
    <message>
        <location filename="../src/ui/quick/macos-chat-toolbar.mm" line="+205"/>
        <location line="+29"/>
        <source>Hide sidebar</source>
        <translation>إخفاء الشريط الجانبي</translation>
    </message>
    <message>
        <location line="-28"/>
        <source>Search conversations</source>
        <translation>البحث في المحادثات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New chat</source>
        <translation>محادثة جديدة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in conversation</source>
        <translation>البحث في المحادثة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Conversation actions</source>
        <translation>إجراءات المحادثة</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Show sidebar</source>
        <translation>إظهار الشريط الجانبي</translation>
    </message>
</context>
<context>
    <name>MacOSGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/macos-global-shortcut-backend.cpp" line="+166"/>
        <location line="+44"/>
        <source>unsupported or invalid trigger</source>
        <translation>تركيبة مفاتيح غير مدعومة أو غير صالحة</translation>
    </message>
    <message>
        <location line="-36"/>
        <source>failed to register hot key (%1)</source>
        <translation>تعذّر تسجيل الاختصار (%1)</translation>
    </message>
</context>
<context>
    <name>MacOSNotesToolbar</name>
    <message>
        <location filename="../src/ui/quick/macos-notes-toolbar.mm" line="+244"/>
        <source>Edit note</source>
        <translation>تعديل الملاحظة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Side by side</source>
        <translation>جنبًا إلى جنب</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Preview note</source>
        <translation>معاينة الملاحظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Note</source>
        <translation>البحث في الملاحظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create Note</source>
        <translation>إنشاء ملاحظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note Actions</source>
        <translation>إجراءات الملاحظة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>View Mode</source>
        <translation>وضع العرض</translation>
    </message>
</context>
<context>
    <name>MacOSSettingsNavigation</name>
    <message>
        <location filename="../src/ui/quick/macos-settings-navigation.mm" line="+148"/>
        <location line="+5"/>
        <source>Back</source>
        <translation>رجوع</translation>
    </message>
    <message>
        <location line="-2"/>
        <location line="+3"/>
        <source>Forward</source>
        <translation>للأمام</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Navigation</source>
        <translation>التنقّل</translation>
    </message>
</context>
<context>
    <name>MacSettingsRootItem</name>
    <message>
        <location filename="../src/root-search/macos-settings/macos-settings-root-provider.mm" line="+140"/>
        <location line="+9"/>
        <source>System Settings</source>
        <translation>إعدادات النظام</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bundle ID</source>
        <translation>مُعرِّف الحزمة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Legacy ID</source>
        <translation>المعرّف القديم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where</source>
        <translation>الموقع</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open %1 Settings</source>
        <translation>فتح إعدادات %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy URL</source>
        <translation>نسخ عنوان URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Bundle ID</source>
        <translation>نسخ معرّف الحزمة</translation>
    </message>
</context>
<context>
    <name>MacSettingsRootProvider</name>
    <message>
        <location line="+14"/>
        <source>System Settings</source>
        <translation>إعدادات النظام</translation>
    </message>
</context>
<context>
    <name>MacosScreenshotProvider</name>
    <message>
        <location filename="../src/services/screenshots/macos/macos-screenshot-provider.mm" line="+99"/>
        <source>Spotlight is unavailable. Showing screenshots and recordings from the screenshot folder.</source>
        <translation>Spotlight غير متاح. تُعرض لقطات الشاشة والتسجيلات من مجلد لقطات الشاشة.</translation>
    </message>
</context>
<context>
    <name>MacosUpdateInstaller</name>
    <message>
        <location filename="../src/services/update/macos-update-installer.mm" line="+207"/>
        <source>This installation cannot update itself</source>
        <translation>لا يمكن لهذا التثبيت تحديث نفسه</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Mounting update image…</source>
        <translation>جارٍ تركيب صورة التحديث…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Failed to mount the update image</source>
        <translation>تعذّر تركيب صورة التحديث</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not find the update image mount point</source>
        <translation>تعذّر العثور على نقطة تركيب صورة التحديث</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Verifying update…</source>
        <translation>جارٍ التحقق من التحديث…</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Installing update…</source>
        <translation>جارٍ تثبيت التحديث…</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to stage update: %1</source>
        <translation>تعذّر تجهيز التحديث: %1</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Failed to move the current app aside: %1</source>
        <translation>تعذّر نقل التطبيق الحالي جانبًا: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to install the new app: %1</source>
        <translation>تعذّر تثبيت التطبيق الجديد: %1</translation>
    </message>
</context>
<context>
    <name>ManageAiCommandsCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-11"/>
        <source>Manage AI Commands</source>
        <translation>إدارة أوامر الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rewrite the selected text in any app with your own AI instructions.</source>
        <translation>إعادة صياغة النص المحدد في أي تطبيق باستخدام تعليماتك الخاصة للذكاء الاصطناعي.</translation>
    </message>
</context>
<context>
    <name>ManageFallbackActions</name>
    <message>
        <location filename="../src/actions/fallback-actions.hpp" line="+15"/>
        <source>Manage Fallback Actions</source>
        <translation>إدارة الإجراءات الاحتياطية</translation>
    </message>
</context>
<context>
    <name>ManageFallbackCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/configure-fallback-command.hpp" line="+11"/>
        <source>Configure Fallback Commands</source>
        <translation>ضبط الأوامر الاحتياطية</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Configure what commands are to be presented as fallback options when nothing matches the search in the root search.</source>
        <translation>تحديد الأوامر التي تُعرض كخيارات احتياطية عندما لا يطابق البحث أي شيء في البحث الرئيسي.</translation>
    </message>
</context>
<context>
    <name>ManageFallbackViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-view-host.cpp" line="+12"/>
        <source>Search commands...</source>
        <translation>البحث في الأوامر...</translation>
    </message>
</context>
<context>
    <name>ManageShortcutsCommand</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-extension.hpp" line="+13"/>
        <source>Manage Shortcuts</source>
        <translation>إدارة الاختصارات</translation>
    </message>
</context>
<context>
    <name>ManageShortcutsSection</name>
    <message>
        <location filename="../src/builtins/shortcut/manage-shortcuts-model.hpp" line="+17"/>
        <source>Shortcuts ({count})</source>
        <translation>الاختصارات ({count})</translation>
    </message>
</context>
<context>
    <name>ManageShortcutsViewHost</name>
    <message>
        <location filename="../src/builtins/shortcut/manage-shortcuts-view-host.cpp" line="+26"/>
        <source>Search shortcuts...</source>
        <translation>البحث في الاختصارات...</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Application</source>
        <translation>التطبيق</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 (Default)</source>
        <translation>%1 (افتراضي)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Opened</source>
        <translation>مرات الفتح</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Last Opened</source>
        <translation>آخر فتح</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Never</source>
        <translation>أبدًا</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Created at</source>
        <translation>تاريخ الإنشاء</translation>
    </message>
</context>
<context>
    <name>ManageSnippetsCommand</name>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-command.hpp" line="+10"/>
        <source>Manage Snippets</source>
        <translation>إدارة المقتطفات</translation>
    </message>
</context>
<context>
    <name>ManageSnippetsSection</name>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-model.cpp" line="+33"/>
        <source>Copy to clipboard</source>
        <translation>نسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied to clipboard</source>
        <translation>نُسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to copy to clipboard</source>
        <translation>تعذّر النسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Edit snippet</source>
        <translation>تعديل المقتطف</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Duplicate snippet</source>
        <translation>تكرار المقتطف</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove snippet</source>
        <translation>إزالة المقتطف</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove snippet</source>
        <translation>تعذّرت إزالة المقتطف</translation>
    </message>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-model.hpp" line="+18"/>
        <source>Snippets ({count})</source>
        <translation>المقتطفات ({count})</translation>
    </message>
</context>
<context>
    <name>ManageSnippetsViewHost</name>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-view-host.cpp" line="+12"/>
        <source>No snippets</source>
        <translation>لا توجد مقتطفات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a snippet to get started</source>
        <translation>أنشئ مقتطفًا للبدء</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Search for snippets...</source>
        <translation>البحث في المقتطفات...</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Text</source>
        <translation>نص</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>File</source>
        <translation>ملف</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Type</source>
        <translation>النوع</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Created at</source>
        <translation>تاريخ الإنشاء</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Updated at</source>
        <translation>تاريخ التحديث</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Keyword</source>
        <translation>الكلمة المفتاحية</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Voice phrase</source>
        <translation>العبارة الصوتية</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Apps</source>
        <translation>التطبيقات</translation>
    </message>
    <message>
        <location line="+68"/>
        <source>Create snippet</source>
        <translation>إنشاء مقتطف</translation>
    </message>
</context>
<context>
    <name>MarkItemAsFavorite</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="-80"/>
        <source>Mark as favorite</source>
        <translation>تمييز كمفضّل</translation>
    </message>
</context>
<context>
    <name>MarkdownEditor</name>
    <message>
        <location filename="../../lib/markdown-editor/MarkdownEditor.qml" line="+21"/>
        <source>Start writing…</source>
        <translation>ابدأ الكتابة…</translation>
    </message>
    <message>
        <location line="+168"/>
        <source>Markdown editor</source>
        <translation>محرّر Markdown</translation>
    </message>
</context>
<context>
    <name>MarkdownImageMenu</name>
    <message>
        <location filename="../src/ui/qml/markdown/MarkdownImageMenu.qml" line="+16"/>
        <source>Preview Image</source>
        <translation>معاينة الصورة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Image</source>
        <translation>نسخ الصورة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open Link</source>
        <translation>فتح الرابط</translation>
    </message>
</context>
<context>
    <name>MarkdownModel</name>
    <message>
        <location filename="../src/ui/quick/markdown-model.cpp" line="+887"/>
        <source>Could not copy the image.</source>
        <translation>تعذّر نسخ الصورة.</translation>
    </message>
</context>
<context>
    <name>MarkdownShowcase</name>
    <message>
        <location filename="../src/builtins/internal/markdown-showcase-command.hpp" line="+193"/>
        <source>Markdown Showcase</source>
        <translation>معرض Markdown</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Preview all supported markdown features</source>
        <translation>معاينة جميع ميزات Markdown المدعومة</translation>
    </message>
</context>
<context>
    <name>MarkdownShowcaseView</name>
    <message>
        <location line="-182"/>
        <source>Close</source>
        <translation>إغلاق</translation>
    </message>
</context>
<context>
    <name>McpServer</name>
    <message>
        <location filename="../src/services/ai/mcp/mcp-server.cpp" line="+223"/>
        <source>The tool did not return a result.</source>
        <translation>لم تُرجع الأداة أي نتيجة.</translation>
    </message>
</context>
<context>
    <name>MdCallout</name>
    <message>
        <location filename="../src/ui/qml/markdown/MdCallout.qml" line="+35"/>
        <source>Caution</source>
        <translation>تحذير شديد</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Warning</source>
        <translation>تحذير</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Important</source>
        <translation>مهم</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tip</source>
        <translation>تلميح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Note</source>
        <translation>ملاحظة</translation>
    </message>
</context>
<context>
    <name>MdCodeBlock</name>
    <message>
        <location filename="../src/ui/qml/markdown/MdCodeBlock.qml" line="+60"/>
        <source>Copied!</source>
        <translation>نُسخ!</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
</context>
<context>
    <name>MdImage</name>
    <message>
        <location filename="../src/ui/qml/markdown/MdImage.qml" line="+43"/>
        <location line="+111"/>
        <source>Image</source>
        <translation>صورة</translation>
    </message>
    <message>
        <location line="-110"/>
        <location line="+94"/>
        <source>Preview image</source>
        <translation>معاينة الصورة</translation>
    </message>
    <message>
        <location line="-60"/>
        <source>Image unavailable</source>
        <translation>الصورة غير متاحة</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Click to preview. Drag to copy.</source>
        <translation>انقر للمعاينة. اسحب للنسخ.</translation>
    </message>
</context>
<context>
    <name>MediaExtension</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+324"/>
        <source>Media</source>
        <translation>الوسائط</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Control media playback and system audio</source>
        <translation>التحكم في تشغيل الوسائط وصوت النظام</translation>
    </message>
</context>
<context>
    <name>MenuBarMenuSection</name>
    <message>
        <location filename="../src/builtins/vicinae/menu-bar-search-view-host.hpp" line="+38"/>
        <source>Results ({count} items)</source>
        <translation>النتائج (العناصر: {count})</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Run Menu Item</source>
        <translation>تنفيذ عنصر القائمة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open in Menu Bar</source>
        <translation>فتح في شريط القوائم</translation>
    </message>
</context>
<context>
    <name>MenuBarSearchViewHost</name>
    <message>
        <location line="+22"/>
        <source>Filter by menu item title...</source>
        <translation>التصفية حسب عنوان عنصر القائمة...</translation>
    </message>
</context>
<context>
    <name>MissingPreferenceView</name>
    <message>
        <location filename="../src/ui/qml/views/MissingPreferenceView.qml" line="+30"/>
        <source>Welcome to %1</source>
        <translation>مرحبًا بك في %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Before you can use this command, you need to fill in the required preference fields below.</source>
        <translation>قبل استخدام هذا الأمر، يجب ملء حقول التفضيلات المطلوبة أدناه.</translation>
    </message>
    <message>
        <location line="+130"/>
        <source>Select an app…</source>
        <translation>اختيار تطبيق…</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Add app…</source>
        <translation>إضافة تطبيق…</translation>
    </message>
</context>
<context>
    <name>MissingPreferenceViewHost</name>
    <message>
        <location filename="../src/extension/views/missing-preference-view-host.cpp" line="+238"/>
        <source>Save preferences</source>
        <translation>حفظ التفضيلات</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Please fill in all required fields</source>
        <translation>يُرجى ملء جميع الحقول المطلوبة</translation>
    </message>
</context>
<context>
    <name>MistralFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-84"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>طريقة عرض هذا الخادم في قوائم النماذج.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>عنوان URL للخادم</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Base URL of the OpenAI-compatible API, including the version prefix if the server has one.</source>
        <translation>عنوان URL الأساسي لواجهة API المتوافقة مع OpenAI، متضمنًا بادئة الإصدار إن كانت للخادم بادئة.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API Key</source>
        <translation>مفتاح API</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Leave empty if the server does not require one.</source>
        <translation>اتركه فارغًا إذا كان الخادم لا يتطلب مفتاحًا.</translation>
    </message>
</context>
<context>
    <name>ModelDownload</name>
    <message>
        <location filename="../src/services/local-model-registry/model-download.cpp" line="+66"/>
        <source>Could not create %1: %2</source>
        <translation>تعذّر إنشاء %1: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not open %1 for writing: %2</source>
        <translation>تعذّر فتح %1 للكتابة: %2</translation>
    </message>
    <message>
        <location line="+99"/>
        <source>Could not write %1: %2</source>
        <translation>تعذّرت الكتابة في %1: %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Server could not resume the download</source>
        <translation>تعذّر على الخادم استئناف التنزيل</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rate limited by the server</source>
        <translation>قيّد الخادم معدل الطلبات</translation>
    </message>
    <message numerus="yes">
        <location line="+17"/>
        <source>Gave up after %n attempt(s): %1</source>
        <translation>
            <numerusform>توقّف التنزيل: %1</numerusform>
            <numerusform>توقّف التنزيل بعد محاولة واحدة: %1</numerusform>
            <numerusform>توقّف التنزيل بعد محاولتين: %1</numerusform>
            <numerusform>توقّف التنزيل بعد %n محاولات: %1</numerusform>
            <numerusform>توقّف التنزيل بعد %n محاولة: %1</numerusform>
            <numerusform>توقّف التنزيل بعد %n محاولة: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Downloaded file has the wrong size (%1 instead of %2 bytes)</source>
        <translation>حجم الملف المنزَّل غير صحيح (%1 بدلًا من %2 بايت)</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Checksum mismatch, the downloaded file was discarded</source>
        <translation>عدم تطابق المجموع الاختباري، تم تجاهل الملف المنزَّل</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not move the download into place: %1</source>
        <translation>تعذّر نقل الملف المنزَّل إلى موضعه: %1</translation>
    </message>
</context>
<context>
    <name>MoveFavoriteDownAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="+53"/>
        <source>Move down in favorites</source>
        <translation>نقل لأسفل في المفضلة</translation>
    </message>
</context>
<context>
    <name>MoveFavoriteUpAction</name>
    <message>
        <location line="-9"/>
        <source>Move up in favorites</source>
        <translation>نقل لأعلى في المفضلة</translation>
    </message>
</context>
<context>
    <name>NavigationController</name>
    <message>
        <location filename="../src/navigation-controller.cpp" line="+765"/>
        <source>Extension manager is not running</source>
        <translation>مدير الإضافات لا يعمل</translation>
    </message>
</context>
<context>
    <name>NewsService</name>
    <message>
        <location filename="../src/services/news/news-service.cpp" line="+68"/>
        <source>Telemetry</source>
        <translation>بيانات القياس عن بُعد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>We now collect basic usage statistics on startup</source>
        <translation>نجمع الآن إحصاءات استخدام أساسية عند بدء التشغيل</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Learn more</source>
        <translation>معرفة المزيد</translation>
    </message>
</context>
<context>
    <name>NextTrackCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="-217"/>
        <location line="+26"/>
        <source>Next Track</source>
        <translation>المقطع التالي</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Skip to the next track</source>
        <translation>التخطي إلى المقطع التالي</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>player</source>
        <translation>مشغّل الوسائط</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>%1 cannot skip to the next track</source>
        <translation>لا يمكن لـ %1 التخطي إلى المقطع التالي</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to skip to the next track</source>
        <translation>تعذّر التخطي إلى المقطع التالي</translation>
    </message>
</context>
<context>
    <name>NoteTagsPanel</name>
    <message>
        <location filename="../src/builtins/notes/notes-tags.hpp" line="-54"/>
        <source>Type to create a tag</source>
        <translation>اكتب لإنشاء وسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter or create a tag…</source>
        <translation>تصفية الوسوم أو إنشاء وسم…</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Create tag “%1”</source>
        <translation>إنشاء الوسم “%1”</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Could not change tags. %1</source>
        <translation>تعذّر تغيير الوسوم. %1</translation>
    </message>
</context>
<context>
    <name>Notes::Store</name>
    <message>
        <location filename="../src/services/notes/notes-attachments.cpp" line="+60"/>
        <source>The attachment folder must not be a symbolic link.</source>
        <translation>يجب ألا يكون مجلد المرفقات رابطًا رمزيًا.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not create a writable attachment folder.</source>
        <translation>تعذّر إنشاء مجلد مرفقات قابل للكتابة.</translation>
    </message>
    <message>
        <location line="+110"/>
        <source>Could not save the image.</source>
        <translation>تعذّر حفظ الصورة.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Only files can be attached to a note.</source>
        <translation>يمكن إرفاق الملفات فقط بالملاحظة.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Image</source>
        <translation>صورة</translation>
    </message>
    <message>
        <location line="+27"/>
        <location line="+2"/>
        <source>An attachment with this name already exists.</source>
        <translation>يوجد مرفق بهذا الاسم بالفعل.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not copy an attachment: %1</source>
        <translation>تعذّر نسخ أحد المرفقات: %1</translation>
    </message>
    <message>
        <location filename="../src/services/notes/notes-store.cpp" line="+71"/>
        <source>Untitled Note</source>
        <translation>ملاحظة بلا عنوان</translation>
    </message>
    <message>
        <location line="+145"/>
        <source>This note already exists.</source>
        <translation>هذه الملاحظة موجودة بالفعل.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The default notes directory is unavailable or read-only. Choose another in Settings.</source>
        <translation>مجلد الملاحظات الافتراضي غير متاح أو للقراءة فقط. اختر مجلدًا آخر من الإعدادات.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This note was moved or deleted outside Vicinae. Save a copy to keep your changes.</source>
        <translation>نُقلت هذه الملاحظة أو حُذفت خارج Vicinae. احفظ نسخة منها للاحتفاظ بتغييراتك.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This note is read-only. Save a copy to keep your changes.</source>
        <translation>هذه الملاحظة للقراءة فقط. احفظ نسخة منها للاحتفاظ بتغييراتك.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This note changed outside Vicinae. Save a copy to keep your changes, or reload the file.</source>
        <translation>تغيّرت هذه الملاحظة خارج Vicinae. احفظ نسخة منها للاحتفاظ بتغييراتك، أو أعد تحميل الملف.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not rename this note.</source>
        <translation>تعذّرت إعادة تسمية هذه الملاحظة.</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>This note is read-only.</source>
        <translation>هذه الملاحظة للقراءة فقط.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>This note no longer exists.</source>
        <translation>هذه الملاحظة لم تعد موجودة.</translation>
    </message>
</context>
<context>
    <name>NotesExtension</name>
    <message>
        <location filename="../src/builtins/notes/notes-extension.hpp" line="+26"/>
        <source>Notes</source>
        <translation>الملاحظات</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Search Notes</source>
        <translation>البحث في الملاحظات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find notes by title or content.</source>
        <translation>العثور على الملاحظات حسب العنوان أو المحتوى.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Read Note</source>
        <translation>قراءة ملاحظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the content of a note.</source>
        <translation>قراءة محتوى ملاحظة.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Write Note</source>
        <translation>كتابة ملاحظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create notes and change existing ones.</source>
        <translation>إنشاء ملاحظات وتعديل الملاحظات الموجودة.</translation>
    </message>
</context>
<context>
    <name>NotesPreferences</name>
    <message>
        <location filename="../src/services/notes/notes-preferences.hpp" line="+21"/>
        <source>Default directory</source>
        <translation>المجلد الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save new notes as Markdown files in this directory. It is also included in search. Choose a writable directory, or leave unset to use Vicinae&apos;s notes directory.</source>
        <translation>تُحفظ الملاحظات الجديدة كملفات Markdown في هذا المجلد، ويُضمَّن أيضًا في البحث. اختر مجلدًا قابلًا للكتابة، أو اتركه دون تعيين لاستخدام مجلد ملاحظات Vicinae.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Additional directories</source>
        <translation>مجلدات إضافية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search Markdown files in these directories and their subdirectories, including read-only notes. Removing a directory from this list keeps its files.</source>
        <translation>البحث في ملفات Markdown داخل هذه المجلدات ومجلداتها الفرعية، بما في ذلك الملاحظات المخصصة للقراءة فقط. إزالة مجلد من هذه القائمة لا تحذف ملفاته.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font size</source>
        <translation>حجم الخط</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Text size of the note editor and preview, in points. Leave empty to use the same size as the rest of Vicinae.</source>
        <translation>حجم النص في محرّر الملاحظات والمعاينة، بالنقاط. اتركه فارغًا لاستخدام الحجم نفسه المستخدم في بقية Vicinae.</translation>
    </message>
</context>
<context>
    <name>NotesViewHost</name>
    <message>
        <location filename="../src/builtins/notes/notes-view-host.hpp" line="+49"/>
        <source>Search notes…</source>
        <translation>البحث في الملاحظات…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No notes found</source>
        <translation>لم يُعثر على ملاحظات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a note to start writing.</source>
        <translation>أنشئ ملاحظة لبدء الكتابة.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Untitled Note</source>
        <translation>ملاحظة بلا عنوان</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open Note</source>
        <translation>فتح الملاحظة</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Delete Note</source>
        <translation>حذف الملاحظة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Delete “%1”?</source>
        <translation>حذف “%1”؟</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>This note will be permanently deleted.</source>
        <translation>ستُحذف هذه الملاحظة نهائيًا.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tags</source>
        <translation>الوسوم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Create Note</source>
        <translation>إنشاء ملاحظة</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Could not load notes. %1</source>
        <translation>تعذّر تحميل الملاحظات. %1</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>All Notes</source>
        <translation>كل الملاحظات</translation>
    </message>
</context>
<context>
    <name>NotesWindow</name>
    <message>
        <location filename="../src/ui/qml/notes/NotesWindow.qml" line="+34"/>
        <location line="+41"/>
        <source>Untitled Note</source>
        <translation>ملاحظة بلا عنوان</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Note title</source>
        <translation>عنوان الملاحظة</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Find in Note</source>
        <translation>البحث في الملاحظة</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+5"/>
        <source>Create Note</source>
        <translation>إنشاء ملاحظة</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Edit note</source>
        <translation>تعديل الملاحظة</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Side by side</source>
        <translation>جنبًا إلى جنب</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Preview note</source>
        <translation>معاينة الملاحظة</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Note Actions</source>
        <translation>إجراءات الملاحظة</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search Notes…</source>
        <translation>البحث في الملاحظات…</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keep on Top</source>
        <translation>إبقاء في المقدمة</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Save</source>
        <translation>حفظ</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+48"/>
        <source>Save a Copy</source>
        <translation>حفظ نسخة</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Delete Note…</source>
        <translation>حذف الملاحظة…</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Reload…</source>
        <translation>إعادة تحميل…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Settings</source>
        <translation>الإعدادات</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Undo</source>
        <translation>تراجع</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Redo</source>
        <translation>إعادة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cut</source>
        <translation>قص</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Paste</source>
        <translation>لصق</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select All</source>
        <translation>تحديد الكل</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Find in note…</source>
        <translation>البحث في الملاحظة…</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Previous match</source>
        <translation>التطابق السابق</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Next match</source>
        <translation>التطابق التالي</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close find</source>
        <translation>إغلاق البحث</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Reload Note?</source>
        <translation>إعادة تحميل الملاحظة؟</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Delete Note?</source>
        <translation>حذف الملاحظة؟</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Discard your unsaved changes and reload the file?</source>
        <translation>تجاهل التغييرات غير المحفوظة وإعادة تحميل الملف؟</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>This note will be permanently deleted.</source>
        <translation>ستُحذف هذه الملاحظة نهائيًا.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Cancel</source>
        <translation>إلغاء</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reload</source>
        <translation>إعادة تحميل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Delete</source>
        <translation>حذف</translation>
    </message>
</context>
<context>
    <name>NotesWindowController</name>
    <message>
        <location filename="../src/ui/windows/notes-window-controller.cpp" line="+166"/>
        <source>Could not open this note. Close this window and try again.</source>
        <translation>تعذّر فتح هذه الملاحظة. أغلق هذه النافذة وحاول مجددًا.</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>Could not save this note. %1</source>
        <translation>تعذّر حفظ هذه الملاحظة. %1</translation>
    </message>
    <message>
        <location line="+63"/>
        <location line="+5"/>
        <source>Could not add the attachment. %1</source>
        <translation>تعذّرت إضافة المرفق. %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The selected text changed while adding the attachment. Try adding it again.</source>
        <translation>تغيّر النص المحدد أثناء إضافة المرفق. حاول إضافته مجددًا.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Opening…</source>
        <translation>جارٍ الفتح…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Adding attachment…</source>
        <translation>جارٍ إضافة المرفق…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read-only</source>
        <translation>للقراءة فقط</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>The file is unavailable. Save a copy to keep this note.</source>
        <translation>الملف غير متاح. احفظ نسخة للاحتفاظ بهذه الملاحظة.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Could not reload this note. Your changes are still here.</source>
        <translation>تعذّرت إعادة تحميل هذه الملاحظة. تغييراتك لا تزال موجودة.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Could not save a copy. %1</source>
        <translation>تعذّر حفظ نسخة. %1</translation>
    </message>
    <message>
        <location line="+83"/>
        <source>Could not delete this note. Try again.</source>
        <translation>تعذّر حذف هذه الملاحظة. حاول مجددًا.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not delete note.</source>
        <translation>تعذّر حذف الملاحظة.</translation>
    </message>
</context>
<context>
    <name>NotesWindowManager</name>
    <message>
        <location line="+47"/>
        <source>Could not delete note.</source>
        <translation>تعذّر حذف الملاحظة.</translation>
    </message>
</context>
<context>
    <name>NowPlayingCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+46"/>
        <source>Now Playing</source>
        <translation>قيد التشغيل الآن</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Browse and control running media players</source>
        <translation>تصفّح مشغّلات الوسائط العاملة والتحكم فيها</translation>
    </message>
</context>
<context>
    <name>NowPlayingViewHost</name>
    <message>
        <location filename="../src/builtins/media/now-playing-view-host.hpp" line="+27"/>
        <source>Search players...</source>
        <translation>البحث في المشغّلات...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Players</source>
        <translation>المشغّلات</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Playing</source>
        <translation>قيد التشغيل</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paused</source>
        <translation>متوقف مؤقتًا</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Pause</source>
        <translation>إيقاف مؤقت</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Play</source>
        <translation>تشغيل</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Next Track</source>
        <translation>المقطع التالي</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Previous Track</source>
        <translation>المقطع السابق</translation>
    </message>
</context>
<context>
    <name>NullUpdateInstaller</name>
    <message>
        <location filename="../src/services/update/null-update-installer.hpp" line="+14"/>
        <source>Self update is not supported on this platform</source>
        <translation>التحديث الذاتي غير مدعوم على هذه المنصة</translation>
    </message>
</context>
<context>
    <name>OAuthOverlayView</name>
    <message>
        <location filename="../src/ui/qml/views/OAuthOverlayView.qml" line="+29"/>
        <source>Back</source>
        <translation>رجوع</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Continue with %1</source>
        <translation>المتابعة باستخدام %1</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>You&apos;re in!</source>
        <translation>تم الاتصال!</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Successfully connected to %1.
Back to command in an instant...</source>
        <translation>تم الاتصال بـ %1 بنجاح.
ستعود إلى الأمر خلال لحظات...</translation>
    </message>
</context>
<context>
    <name>OAuthTokenStoreCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-33"/>
        <source>Manage OAuth Token Sets</source>
        <translation>إدارة مجموعات رموز OAuth</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Manage OAuth token sets that have been saved by extensions providing OAuth integrations.</source>
        <translation>إدارة مجموعات رموز OAuth التي حفظتها الإضافات التي توفّر تكاملات OAuth.</translation>
    </message>
</context>
<context>
    <name>OAuthTokenStoreSection</name>
    <message>
        <location filename="../src/builtins/vicinae/oauth-token-store-model.cpp" line="+21"/>
        <source>Expired</source>
        <translation>منتهي الصلاحية</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Remove token set</source>
        <translation>إزالة مجموعة الرموز</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You will need to go through the OAuth login flow again the next time you want to use this service</source>
        <translation>سيلزم المرور بعملية تسجيل الدخول عبر OAuth مجددًا في المرة القادمة التي تستخدم فيها هذه الخدمة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to remove token set</source>
        <translation>تعذّرت إزالة مجموعة الرموز</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Token set removed</source>
        <translation>أُزيلت مجموعة الرموز</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Access Token</source>
        <translation>نسخ رمز الوصول</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Refresh Token</source>
        <translation>نسخ رمز التحديث</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy ID Token</source>
        <translation>نسخ رمز الهوية (ID Token)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Scopes</source>
        <translation>نسخ النطاقات</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Expiration Date</source>
        <translation>نسخ تاريخ انتهاء الصلاحية</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/oauth-token-store-model.hpp" line="+17"/>
        <source>OAuth Token Sets ({count})</source>
        <translation>مجموعات رموز OAuth ({count})</translation>
    </message>
</context>
<context>
    <name>OAuthTokenStoreViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/oauth-token-store-view-host.cpp" line="+12"/>
        <source>Search token sets...</source>
        <translation>البحث في مجموعات الرموز...</translation>
    </message>
</context>
<context>
    <name>OllamaFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-52"/>
        <source>API Key</source>
        <translation>مفتاح API</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your OpenAI API key. You can create one in the OpenAI platform dashboard.</source>
        <translation>مفتاح OpenAI API الخاص بك. يمكنك إنشاء واحد من لوحة تحكم منصة OpenAI.</translation>
    </message>
</context>
<context>
    <name>OnboardingWindow</name>
    <message>
        <location filename="../src/ui/qml/onboarding/OnboardingWindow.qml" line="+41"/>
        <source>Grant Access</source>
        <translation>منح الإذن</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Granted</source>
        <translation>ممنوح</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+40"/>
        <source>Welcome to Vicinae</source>
        <translation>مرحبًا بك في Vicinae</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Let&apos;s set it up. It only takes a minute.</source>
        <translation>لنبدأ الإعداد. لن يستغرق الأمر سوى دقيقة.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Permissions</source>
        <translation>الأذونات</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Vicinae needs additional permissions in order to make the best of your Mac.</source>
        <translation>يحتاج Vicinae إلى أذونات إضافية للاستفادة القصوى من جهاز Mac.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Accessibility</source>
        <translation>تسهيلات الاستخدام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Used to paste, expand snippets, and move windows.</source>
        <translation>يُستخدم للصق وتوسيع المقتطفات ونقل النوافذ.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Full Disk Access</source>
        <translation>الوصول الكامل إلى القرص</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Allows file search to cover your entire disk.</source>
        <translation>يتيح للبحث عن الملفات أن يشمل القرص بأكمله.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Notifications</source>
        <translation>الإشعارات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Allows extensions to send desktop notifications.</source>
        <translation>يتيح للإضافات إرسال إشعارات سطح المكتب.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Without accessibility access, paste, snippet expansion, and window management are unavailable.</source>
        <translation>بدون إذن تسهيلات الاستخدام، لن يتوفر اللصق وتوسيع المقتطفات وإدارة النوافذ.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Full disk access needs to be explicitly enabled if you want file search to cover all your files.</source>
        <translation>يجب تفعيل الوصول الكامل إلى القرص صراحةً إذا أردت أن يشمل البحث عن الملفات جميع ملفاتك.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Make it your own</source>
        <translation>خصّصه كما تريد</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>You will be able to change these settings later.</source>
        <translation>يمكنك تغيير هذه الإعدادات لاحقًا.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Theme</source>
        <translation>السمة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shared across the entire app.</source>
        <translation>تُطبَّق على التطبيق بأكمله.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Global hotkey</source>
        <translation>الاختصار العام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens the launcher from anywhere.</source>
        <translation>يفتح المشغّل من أي مكان.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Bind a key to &quot;vicinae toggle&quot;</source>
        <translation>اربط مفتاحًا بالأمر &quot;vicinae toggle&quot;</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Open Docs</source>
        <translation>فتح التوثيق</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Launch at login</source>
        <translation>التشغيل عند تسجيل الدخول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starts Vicinae in the background at login.</source>
        <translation>يشغّل Vicinae في الخلفية عند تسجيل الدخول.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Setup complete</source>
        <translation>اكتمل الإعداد</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Vicinae is running. Open the launcher with:</source>
        <translation>Vicinae يعمل الآن. افتح المشغّل باستخدام:</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Vicinae is running. Bind a key to &quot;vicinae toggle&quot; to open it from anywhere.</source>
        <translation>Vicinae يعمل الآن. اربط مفتاحًا بالأمر &quot;vicinae toggle&quot; لفتحه من أي مكان.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Vicinae is open source software.</source>
        <translation>Vicinae برنامج مفتوح المصدر.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Sponsor</source>
        <translation>ادعم المشروع</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Back</source>
        <translation>رجوع</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Finish</source>
        <translation>إنهاء</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue</source>
        <translation>متابعة</translation>
    </message>
</context>
<context>
    <name>OpenAICompatibleFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+68"/>
        <source>Command</source>
        <translation>الأمر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Command that starts the agent in ACP mode. Leave empty to find it automatically.</source>
        <translation>الأمر الذي يشغّل الوكيل في وضع ACP. اتركه فارغًا للعثور عليه تلقائيًا.</translation>
    </message>
</context>
<context>
    <name>OpenAIFields</name>
    <message>
        <location line="-60"/>
        <source>API Key</source>
        <translation>مفتاح API</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your Groq API key. You can create one in the Groq console.</source>
        <translation>مفتاح Groq API الخاص بك. يمكنك إنشاء واحد من وحدة تحكم Groq.</translation>
    </message>
</context>
<context>
    <name>OpenAppAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="-56"/>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="-89"/>
        <source>Failed to start app</source>
        <translation>تعذّر تشغيل التطبيق</translation>
    </message>
</context>
<context>
    <name>OpenAppLocationAction</name>
    <message>
        <location line="-36"/>
        <source>Open Location</source>
        <translation>فتح موقع التطبيق</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to open app location</source>
        <translation>تعذّر فتح موقع التطبيق</translation>
    </message>
</context>
<context>
    <name>OpenBuiltinCommandAction</name>
    <message>
        <location filename="../src/actions/command-actions.hpp" line="+17"/>
        <source>Open command</source>
        <translation>فتح الأمر</translation>
    </message>
</context>
<context>
    <name>OpenCalculatorHistoryAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+9"/>
        <source>Open Calculator History</source>
        <translation>فتح سجل الآلة الحاسبة</translation>
    </message>
</context>
<context>
    <name>OpenClipboardSelectionAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="-5"/>
        <source>Failed to read clipboard data</source>
        <translation>تعذّرت قراءة بيانات الحافظة</translation>
    </message>
</context>
<context>
    <name>OpenCompletedShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-32"/>
        <source>Open shortcut</source>
        <translation>فتح الاختصار</translation>
    </message>
</context>
<context>
    <name>OpenCompletedShortcutWithAction</name>
    <message>
        <location line="+114"/>
        <source>Open with...</source>
        <translation>فتح باستخدام...</translation>
    </message>
</context>
<context>
    <name>OpenControlPanelItemAction</name>
    <message>
        <location filename="../src/root-search/control-panel/control-panel-root-provider.cpp" line="+45"/>
        <source>Failed to open settings</source>
        <translation>تعذّر فتح الإعدادات</translation>
    </message>
</context>
<context>
    <name>OpenControlPanelTaskAction</name>
    <message>
        <location line="+26"/>
        <source>Failed to open settings</source>
        <translation>تعذّر فتح الإعدادات</translation>
    </message>
</context>
<context>
    <name>OpenDefaultVicinaeConfig</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-117"/>
        <source>Open Default Config File</source>
        <translation>فتح ملف الإعدادات الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the default vicinae configuration file</source>
        <translation>فتح ملف إعدادات Vicinae الافتراضي</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Failed to open temporary file</source>
        <translation>تعذّر فتح الملف المؤقت</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to open default config file</source>
        <translation>تعذّر فتح ملف الإعدادات الافتراضي</translation>
    </message>
</context>
<context>
    <name>OpenDiscordCommand</name>
    <message>
        <location line="-85"/>
        <source>Join the Discord Server</source>
        <translation>الانضمام إلى خادم Discord</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open link to join the official Vicinae discord server.</source>
        <translation>فتح رابط الانضمام إلى خادم Discord الرسمي لـ Vicinae.</translation>
    </message>
</context>
<context>
    <name>OpenFileAction</name>
    <message>
        <location filename="../src/actions/file-actions.hpp" line="+18"/>
        <source>Open with %1</source>
        <translation>فتح باستخدام %1</translation>
    </message>
</context>
<context>
    <name>OpenInBrowserAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+160"/>
        <source>Failed to open in browser</source>
        <translation>تعذّر الفتح في المتصفح</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Opened in browser</source>
        <translation>فُتح في المتصفح</translation>
    </message>
    <message>
        <location filename="../src/actions/app-actions.hpp" line="+117"/>
        <source>Open in browser</source>
        <translation>فتح في المتصفح</translation>
    </message>
</context>
<context>
    <name>OpenInTerminalAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="-150"/>
        <source>Failed to start app</source>
        <translation>تعذّر تشغيل التطبيق</translation>
    </message>
    <message>
        <location filename="../src/actions/app-actions.hpp" line="-74"/>
        <source>Open in %1</source>
        <translation>فتح في %1</translation>
    </message>
</context>
<context>
    <name>OpenItemPreferencesAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="-28"/>
        <source>Open Preferences</source>
        <translation>فتح التفضيلات</translation>
    </message>
</context>
<context>
    <name>OpenLastChatCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-29"/>
        <source>Open Last AI Chat</source>
        <translation>فتح آخر محادثة ذكاء اصطناعي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick up your most recent AI conversation.</source>
        <translation>استئناف أحدث محادثة مع الذكاء الاصطناعي.</translation>
    </message>
</context>
<context>
    <name>OpenRawProgramAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+35"/>
        <source>Failed to start app</source>
        <translation>تعذّر تشغيل التطبيق</translation>
    </message>
    <message>
        <location filename="../src/actions/app-actions.hpp" line="+25"/>
        <source>Execute program</source>
        <translation>تنفيذ البرنامج</translation>
    </message>
</context>
<context>
    <name>OpenRouterFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+19"/>
        <source>API Key</source>
        <translation>مفتاح API</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your Mistral AI API key. You can find it in your Mistral dashboard.</source>
        <translation>مفتاح Mistral AI API الخاص بك. تجده في لوحة تحكم Mistral.</translation>
    </message>
</context>
<context>
    <name>OpenSettingsCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+100"/>
        <source>Open Vicinae Settings</source>
        <translation>فتح إعدادات Vicinae</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the vicinae settings window, which is an independent floating window.</source>
        <translation>فتح نافذة إعدادات Vicinae، وهي نافذة عائمة مستقلة.</translation>
    </message>
</context>
<context>
    <name>OpenSettingsPaneAction</name>
    <message>
        <location filename="../src/root-search/macos-settings/macos-settings-root-provider.mm" line="-143"/>
        <source>Failed to open System Settings</source>
        <translation>تعذّر فتح إعدادات النظام</translation>
    </message>
</context>
<context>
    <name>OpenShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-161"/>
        <source>No default app to open %1</source>
        <translation>لا يوجد تطبيق افتراضي لفتح %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No app with id %1</source>
        <translation>لا يوجد تطبيق بالمعرّف %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+7"/>
        <source>Open shortcut</source>
        <translation>فتح الاختصار</translation>
    </message>
</context>
<context>
    <name>OpenShortcutFromSearchText</name>
    <message>
        <location line="+43"/>
        <source>Open shortcut</source>
        <translation>فتح الاختصار</translation>
    </message>
</context>
<context>
    <name>OpenVicinaeConfig</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-76"/>
        <source>Open Config File</source>
        <translation>فتح ملف الإعدادات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the main vicinae configuration file</source>
        <translation>فتح ملف إعدادات Vicinae الرئيسي</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Show Log File</source>
        <translation>إظهار ملف السجل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the Vicinae log file in your file browser</source>
        <translation>فتح ملف سجل Vicinae في مدير الملفات</translation>
    </message>
</context>
<context>
    <name>OpenWindowsSettingAction</name>
    <message>
        <location filename="../src/root-search/windows-settings/windows-settings-root-provider.cpp" line="+147"/>
        <source>Failed to open settings</source>
        <translation>تعذّر فتح الإعدادات</translation>
    </message>
</context>
<context>
    <name>OpenWithAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+119"/>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+36"/>
        <source>Open with...</source>
        <translation>فتح باستخدام...</translation>
    </message>
</context>
<context>
    <name>PasteLastScreenshotCommand</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-extension.hpp" line="+30"/>
        <source>Paste Last Screenshot</source>
        <translation>لصق آخر لقطة شاشة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Paste the most recent saved screenshot into the active app.</source>
        <translation>لصق أحدث لقطة شاشة محفوظة في التطبيق النشط.</translation>
    </message>
</context>
<context>
    <name>PasteToFocusedWindowAction</name>
    <message>
        <location filename="../src/actions/clipboard-actions.hpp" line="+16"/>
        <source>Paste to %1</source>
        <translation>لصق في %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Paste to active window</source>
        <translation>لصق في النافذة النشطة</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Copy to focused window</source>
        <translation>نسخ إلى النافذة النشطة</translation>
    </message>
</context>
<context>
    <name>PinCalculatorHistoryRecordAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+28"/>
        <source>Entry pinned</source>
        <translation>ثُبّت الإدخال</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pin entry</source>
        <translation>تثبيت الإدخال</translation>
    </message>
</context>
<context>
    <name>PinClipboardAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+31"/>
        <source>Selection pinned</source>
        <translation>ثُبّت العنصر</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Selection unpinned</source>
        <translation>أُلغي تثبيت العنصر</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to change pin status</source>
        <translation>تعذّر تغيير حالة التثبيت</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Pin</source>
        <translation>تثبيت</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Unpin</source>
        <translation>إلغاء التثبيت</translation>
    </message>
</context>
<context>
    <name>PinEmojiAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="-345"/>
        <source>Pin emoji</source>
        <translation>تثبيت الرمز التعبيري</translation>
    </message>
</context>
<context>
    <name>PinWindowAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="+37"/>
        <source>Unpin from all workspaces</source>
        <translation>إلغاء التثبيت من كل مساحات العمل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Pin to all workspaces</source>
        <translation>تثبيت في كل مساحات العمل</translation>
    </message>
</context>
<context>
    <name>PlayPauseCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="-100"/>
        <source>Play / Pause</source>
        <translation>تشغيل / إيقاف مؤقت</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle playback of the active media player</source>
        <translation>تبديل التشغيل في مشغّل الوسائط النشط</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>player</source>
        <translation>مشغّل الوسائط</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to toggle playback</source>
        <translation>تعذّر تبديل التشغيل</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Paused</source>
        <translation>متوقف مؤقتًا</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Playing %1</source>
        <translation>جارٍ تشغيل %1</translation>
    </message>
</context>
<context>
    <name>PowerCommandPreferences</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-285"/>
        <source>Ask for confirmation</source>
        <translation>طلب التأكيد</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Custom program</source>
        <translation>برنامج مخصص</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom shell command to run instead of the default implementation</source>
        <translation>أمر shell مخصص يُنفَّذ بدلًا من التنفيذ الافتراضي</translation>
    </message>
</context>
<context>
    <name>PowerManagementCommand</name>
    <message>
        <location line="+33"/>
        <source>Failed to execute custom program %1</source>
        <translation>تعذّر تنفيذ البرنامج المخصص %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Are you sure</source>
        <translation>هل أنت متأكد</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>High-impact operation, please confirm</source>
        <translation>عملية ذات تأثير كبير، يُرجى التأكيد</translation>
    </message>
</context>
<context>
    <name>PowerManagementExtension</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.hpp" line="+8"/>
        <source>Power Management</source>
        <translation>إدارة الطاقة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Power off, suspend, sleep, hibernate your computer.</source>
        <translation>إيقاف تشغيل الحاسوب أو تعليقه أو وضعه في وضع السكون أو الإسبات.</translation>
    </message>
</context>
<context>
    <name>PowerOffCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+137"/>
        <source>Power Off System</source>
        <translation>إيقاف تشغيل النظام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Power off the system</source>
        <translation>إيقاف تشغيل النظام</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>System cannot power off</source>
        <translation>لا يمكن إيقاف تشغيل النظام</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to power off</source>
        <translation>تعذّر إيقاف التشغيل</translation>
    </message>
</context>
<context>
    <name>PreferenceSchema</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-preferences.hpp" line="+26"/>
        <source>Transcription model</source>
        <translation>نموذج النسخ الصوتي</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Model used to turn your voice into text. You can configure cloud options, or Vicinae can download and run local transcription models for you.</source>
        <translation>النموذج المستخدم لتحويل صوتك إلى نص. يمكنك ضبط خيارات سحابية، أو يمكن لـ Vicinae تنزيل نماذج نسخ محلية وتشغيلها.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>None</source>
        <translation>بلا</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Language</source>
        <translation>اللغة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Language you dictate in. Some models can auto-detect it, others need it set explicitly.</source>
        <translation>اللغة التي تُملي بها. يمكن لبعض النماذج اكتشافها تلقائيًا، بينما يحتاج بعضها إلى تحديدها صراحةً.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Auto-detect</source>
        <translation>اكتشاف تلقائي</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>All languages</source>
        <translation>كل اللغات</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Sound Effects</source>
        <translation>المؤثرات الصوتية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Whether to play a sound effect when starting or stopping dictation.</source>
        <translation>تشغيل مؤثر صوتي عند بدء الإملاء الصوتي أو إيقافه.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pause media</source>
        <translation>إيقاف الوسائط مؤقتًا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pause media players when recording and resume them after. The audio output is muted instead when players cannot be controlled.</source>
        <translation>إيقاف مشغّلات الوسائط مؤقتًا أثناء التسجيل واستئنافها بعده. يُكتم صوت الإخراج بدلًا من ذلك عند تعذّر التحكم في المشغّلات.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Dictation Action</source>
        <translation>إجراء الإملاء الصوتي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What to do after dictation</source>
        <translation>ما يحدث بعد الإملاء الصوتي</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste to active window</source>
        <translation>لصق في النافذة النشطة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to clipboard</source>
        <translation>نسخ إلى الحافظة</translation>
    </message>
    <message>
        <location filename="../src/services/ai/ai-preferences.hpp" line="+52"/>
        <source>Providers</source>
        <translation>المزوّدون</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Local and cloud AI providers. Their models power dictation and Quick AI.</source>
        <translation>مزوّدو الذكاء الاصطناعي المحليون والسحابيون. تشغّل نماذجهم الإملاء الصوتي وQuick AI.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Default model</source>
        <translation>النموذج الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The model new conversations start with in AI Chat and Quick AI, also used by extensions that don&apos;t ask for a specific one.</source>
        <translation>النموذج الذي تبدأ به المحادثات الجديدة في AI Chat وQuick AI، ويُستخدم أيضًا للإضافات التي لا تطلب نموذجًا محددًا.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Custom instructions</source>
        <translation>تعليمات مخصصة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tell the AI how to respond in Quick AI and AI Chat: your language, tone, how long answers should be, or anything it should know about you.</source>
        <translation>أخبر الذكاء الاصطناعي بكيفية الرد في Quick AI وAI Chat: لغتك، والأسلوب، وطول الإجابات، أو أي شيء ينبغي أن يعرفه عنك.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Answer in French. Keep answers short unless I ask for details.</source>
        <translation>أجب بالفرنسية. اجعل الإجابات قصيرة ما لم أطلب تفاصيل.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enable tools</source>
        <translation>تفعيل الأدوات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Allow AI models to use tools from enabled extensions.</source>
        <translation>السماح لنماذج الذكاء الاصطناعي باستخدام أدوات الإضافات المفعّلة.</translation>
    </message>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-45"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this instance is shown in model lists.</source>
        <translation>كيفية ظهور هذا المثيل في قوائم النماذج.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>عنوان URL للخادم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The address of your Ollama instance.</source>
        <translation>عنوان مثيل Ollama الخاص بك.</translation>
    </message>
</context>
<context>
    <name>PreviewFontAction</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="-123"/>
        <source>Preview font</source>
        <translation>معاينة الخط</translation>
    </message>
</context>
<context>
    <name>PreviousTrackCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+43"/>
        <location line="+26"/>
        <source>Previous Track</source>
        <translation>المقطع السابق</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Skip to the previous track</source>
        <translation>الانتقال إلى المقطع السابق</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>player</source>
        <translation>مشغّل الوسائط</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>%1 cannot skip to the previous track</source>
        <translation>لا يمكن لـ %1 الانتقال إلى المقطع السابق</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to skip to the previous track</source>
        <translation>تعذّر الانتقال إلى المقطع السابق</translation>
    </message>
</context>
<context>
    <name>ProgramsSection</name>
    <message>
        <location filename="../src/builtins/system/system-run-model.cpp" line="+52"/>
        <source>Open in %1 (hold)</source>
        <translation>فتح في %1 (مع الإبقاء)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open in %1</source>
        <translation>فتح في %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Copy exec path</source>
        <translation>نسخ مسار الملف التنفيذي</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/system-run-model.hpp" line="+21"/>
        <source>Programs (%1)</source>
        <translation>البرامج (%1)</translation>
    </message>
</context>
<context>
    <name>ProviderSearchSection</name>
    <message>
        <location filename="../src/builtins/root/provider-search-model.hpp" line="+11"/>
        <source>Results ({count})</source>
        <translation>النتائج ({count})</translation>
    </message>
</context>
<context>
    <name>ProviderSearchViewHost</name>
    <message>
        <location filename="../src/builtins/root/provider-search-view-host.cpp" line="+15"/>
        <source>Search %1</source>
        <translation>بحث في %1</translation>
    </message>
</context>
<context>
    <name>PutCalculatorAnswerInSearchBar</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="-20"/>
        <source>Put answer in search bar</source>
        <translation>وضع الناتج في شريط البحث</translation>
    </message>
</context>
<context>
    <name>QObject</name>
    <message>
        <location filename="../src/utils/utils.cpp" line="+48"/>
        <source>in the future</source>
        <translation>في المستقبل</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n year(s) ago</source>
        <translation>
            <numerusform>منذ أقل من سنة</numerusform>
            <numerusform>منذ سنة</numerusform>
            <numerusform>منذ سنتين</numerusform>
            <numerusform>منذ %n سنوات</numerusform>
            <numerusform>منذ %n سنة</numerusform>
            <numerusform>منذ %n سنة</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n month(s) ago</source>
        <translation>
            <numerusform>منذ أقل من شهر</numerusform>
            <numerusform>منذ شهر</numerusform>
            <numerusform>منذ شهرين</numerusform>
            <numerusform>منذ %n أشهر</numerusform>
            <numerusform>منذ %n شهرًا</numerusform>
            <numerusform>منذ %n شهر</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>منذ أقل من يوم</numerusform>
            <numerusform>منذ يوم</numerusform>
            <numerusform>منذ يومين</numerusform>
            <numerusform>منذ %n أيام</numerusform>
            <numerusform>منذ %n يومًا</numerusform>
            <numerusform>منذ %n يوم</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n hour(s) ago</source>
        <translation>
            <numerusform>منذ أقل من ساعة</numerusform>
            <numerusform>منذ ساعة</numerusform>
            <numerusform>منذ ساعتين</numerusform>
            <numerusform>منذ %n ساعات</numerusform>
            <numerusform>منذ %n ساعة</numerusform>
            <numerusform>منذ %n ساعة</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n minute(s) ago</source>
        <translation>
            <numerusform>منذ أقل من دقيقة</numerusform>
            <numerusform>منذ دقيقة</numerusform>
            <numerusform>منذ دقيقتين</numerusform>
            <numerusform>منذ %n دقائق</numerusform>
            <numerusform>منذ %n دقيقة</numerusform>
            <numerusform>منذ %n دقيقة</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>just now</source>
        <translation>الآن</translation>
    </message>
</context>
<context>
    <name>QuickAICommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.cpp" line="+19"/>
        <source>Set up an AI provider</source>
        <translation>إعداد مزوّد ذكاء اصطناعي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Quick AI needs a language model before it can answer. Add an AI provider in the settings.</source>
        <translation>يحتاج Quick AI إلى نموذج لغوي قبل أن يتمكن من الإجابة. أضف مزوّد ذكاء اصطناعي من الإعدادات.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open AI Settings</source>
        <translation>فتح إعدادات الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-23"/>
        <source>Quick AI</source>
        <translation>Quick AI</translation>
    </message>
</context>
<context>
    <name>QuickAIView</name>
    <message>
        <location filename="../src/ui/qml/views/QuickAIView.qml" line="+54"/>
        <source>Open in AI Chat</source>
        <translation>فتح في AI Chat</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Ask anything...</source>
        <translation>اسأل عن أي شيء...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ask a follow-up...</source>
        <translation>اطرح سؤالًا للمتابعة...</translation>
    </message>
</context>
<context>
    <name>QuickAIViewHost</name>
    <message>
        <location filename="../src/builtins/ai/quick-ai-view-host.cpp" line="+82"/>
        <source>Could not load conversations.</source>
        <translation>تعذّر تحميل المحادثات.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Quick AI</source>
        <translation>Quick AI</translation>
    </message>
</context>
<context>
    <name>QuitAppAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="-108"/>
        <source>Quit Application</source>
        <translation>إنهاء التطبيق</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to quit %1</source>
        <translation>تعذّر إنهاء %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Quit %1</source>
        <translation>إنهاء %1</translation>
    </message>
</context>
<context>
    <name>RaycastCompatExtension</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-compat-extension.hpp" line="+15"/>
        <source>Raycast compatibility features</source>
        <translation>ميزات التوافق مع Raycast</translation>
    </message>
</context>
<context>
    <name>RaycastStoreCommand</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-command.hpp" line="+15"/>
        <source>Install compatible extensions from the Raycast store</source>
        <translation>تثبيت الإضافات المتوافقة من Raycast Store</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>
# Welcome to the Raycast Extension Store

Vicinae provides direct integration with the official [Raycast store](https://www.raycast.com/store), allowing you to search and install Raycast extensions directly from Vicinae.
</source>
        <translation>
# مرحبًا بك في Raycast Extension Store

يوفّر Vicinae تكاملًا مباشرًا مع [Raycast Store](https://www.raycast.com/store) الرسمي، مما يتيح لك البحث عن إضافات Raycast وتثبيتها مباشرةً من Vicinae.
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>
Each extension has a colored compatibility indicator showing how well it works on Linux.

Vicinae also has its own [extension store](vicinae://launch/core/store), which does not suffer from these limitations.
</source>
        <translation>
لكل إضافة مؤشر توافق ملوّن يوضّح مدى عملها على Linux.

لدى Vicinae أيضًا [متجر إضافات](vicinae://launch/core/store) خاص به، لا يعاني من هذه القيود.
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>
Vicinae also has its own [extension store](vicinae://launch/core/store).
</source>
        <translation>
لدى Vicinae أيضًا [متجر إضافات](vicinae://launch/core/store) خاص به.
</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Continue to store</source>
        <translation>المتابعة إلى المتجر</translation>
    </message>
</context>
<context>
    <name>RaycastStoreDetailHost</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-detail-host.cpp" line="+41"/>
        <source>Failed to load extension</source>
        <translation>تعذّر تحميل الإضافة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The extension &quot;%1&quot; could not be loaded. It may not exist or the store may be unreachable.</source>
        <translation>تعذّر تحميل الإضافة &quot;%1&quot;. قد لا تكون موجودة أو قد يتعذّر الوصول إلى المتجر.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Extension Store - %1</source>
        <translation>Extension Store - %1</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>This extension should be fully compatible.</source>
        <translation>من المفترض أن تكون هذه الإضافة متوافقة تمامًا.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This extension works but has a few quirks.</source>
        <translation>تعمل هذه الإضافة لكن مع بعض المشكلات البسيطة.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This extension is not compatible.</source>
        <translation>هذه الإضافة غير متوافقة.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No compatibility data is available for this extension.</source>
        <translation>لا تتوفر بيانات توافق لهذه الإضافة.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>No compatibility data is available — this extension may or may not work.</source>
        <translation>لا تتوفر بيانات توافق — قد تعمل هذه الإضافة وقد لا تعمل.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>Extension Store</source>
        <translation>Extension Store</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Report issue</source>
        <translation>الإبلاغ عن مشكلة</translation>
    </message>
</context>
<context>
    <name>RaycastStoreSection</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-model.cpp" line="+46"/>
        <source>Show details</source>
        <translation>إظهار التفاصيل</translation>
    </message>
</context>
<context>
    <name>RaycastStoreViewHost</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-view-host.cpp" line="+36"/>
        <source>Browse Raycast extensions</source>
        <translation>تصفّح إضافات Raycast</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Failed to fetch extensions</source>
        <translation>تعذّر جلب الإضافات</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Extensions</source>
        <translation>الإضافات</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to search extensions</source>
        <translation>تعذّر البحث في الإضافات</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Results</source>
        <translation>النتائج</translation>
    </message>
</context>
<context>
    <name>RebootCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-72"/>
        <source>Reboot System</source>
        <translation>إعادة تشغيل النظام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reboot the system</source>
        <translation>إعادة تشغيل النظام</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>System can&apos;t reboot</source>
        <translation>لا يمكن إعادة تشغيل النظام</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to reboot</source>
        <translation>تعذّرت إعادة التشغيل</translation>
    </message>
</context>
<context>
    <name>RebuildFileIndexCommand</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="-64"/>
        <source>Rebuild File Index</source>
        <translation>إعادة بناء فهرس الملفات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fully rebuild the file index. Running this manually can be useful if the file search feels particularly out of date.</source>
        <translation>إعادة بناء فهرس الملفات بالكامل. قد يفيد تشغيل هذا يدويًا إذا بدت نتائج البحث عن الملفات قديمة جدًا.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rebuilding the entire index can be time consuming and CPU intensive, depending on the number of files present in your home directory.</source>
        <translation>قد تستغرق إعادة بناء الفهرس بالكامل وقتًا طويلًا وتستهلك المعالج بشدة، بحسب عدد الملفات في مجلد المنزل.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset</source>
        <translation>إعادة تعيين</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Index rebuild started...</source>
        <translation>بدأت إعادة بناء الفهرس...</translation>
    </message>
</context>
<context>
    <name>RefreshAppsCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/refresh-apps-command.cpp" line="+15"/>
        <source>Apps successfully refreshed</source>
        <translation>حُدّثت التطبيقات بنجاح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to refresh apps</source>
        <translation>تعذّر تحديث التطبيقات</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/refresh-apps-command.hpp" line="+12"/>
        <source>Refresh Apps</source>
        <translation>تحديث التطبيقات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Force a refresh of the application database. The database should normally automatically update itself on changes, but this can help working around some edge cases.</source>
        <translation>فرض تحديث قاعدة بيانات التطبيقات. يُفترض أن تُحدَّث قاعدة البيانات تلقائيًا عند حدوث تغييرات، لكن هذا قد يساعد في تجاوز بعض الحالات الاستثنائية.</translation>
    </message>
</context>
<context>
    <name>RegisteredTool</name>
    <message>
        <location filename="../src/services/ai/tool-registry.cpp" line="+43"/>
        <source>This tool is not enabled.</source>
        <translation>هذه الأداة غير مفعّلة.</translation>
    </message>
</context>
<context>
    <name>ReloadScriptDirectoriesCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+76"/>
        <source>Reload Script Directories</source>
        <translation>إعادة تحميل مجلدات السكربتات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reload script directories</source>
        <translation>إعادة تحميل مجلدات السكربتات</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>New scan triggered, index will update shortly</source>
        <translation>بدأ فحص جديد، وسيُحدَّث الفهرس قريبًا</translation>
    </message>
</context>
<context>
    <name>RemoveAllCalculatorHistoryRecordsAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+76"/>
        <source>Delete all entries</source>
        <translation>حذف كل الإدخالات</translation>
    </message>
</context>
<context>
    <name>RemoveAllSelectionsAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+28"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All your clipboard history will be lost forever</source>
        <translation>سيُفقد سجل الحافظة بالكامل نهائيًا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete all</source>
        <translation>حذف الكل</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>All selections were removed</source>
        <translation>أُزيلت كل العناصر</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove all selections</source>
        <translation>تعذّرت إزالة كل العناصر</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove all</source>
        <translation>إزالة الكل</translation>
    </message>
</context>
<context>
    <name>RemoveCalculatorHistoryRecordAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="-22"/>
        <source>Entry removed</source>
        <translation>أُزيل الإدخال</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove entry</source>
        <translation>تعذّرت إزالة الإدخال</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Delete entry</source>
        <translation>حذف الإدخال</translation>
    </message>
</context>
<context>
    <name>RemoveSelectionAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="-71"/>
        <source>Entry removed</source>
        <translation>أُزيل الإدخال</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove entry</source>
        <translation>تعذّرت إزالة الإدخال</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove entry</source>
        <translation>إزالة الإدخال</translation>
    </message>
</context>
<context>
    <name>RemoveShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="+33"/>
        <source>Removed link</source>
        <translation>أُزيل الرابط</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove link</source>
        <translation>تعذّرت إزالة الرابط</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Remove link</source>
        <translation>إزالة الرابط</translation>
    </message>
</context>
<context>
    <name>ReportVicinaeBugCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/report-bug-command.hpp" line="+10"/>
        <source>Report a Vicinae Bug</source>
        <translation>الإبلاغ عن خطأ في Vicinae</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Navigate to Vicinae issue creation page with all relevant informations pre-filled.</source>
        <translation>الانتقال إلى صفحة إنشاء مشكلة في Vicinae مع ملء جميع المعلومات ذات الصلة مسبقًا.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Title</source>
        <translation>العنوان</translation>
    </message>
</context>
<context>
    <name>ResetEmojiRankingAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+21"/>
        <source>Reset ranking</source>
        <translation>إعادة تعيين الترتيب</translation>
    </message>
</context>
<context>
    <name>ResetEmojiSkinToneAction</name>
    <message>
        <location line="+34"/>
        <source>Reset to preference</source>
        <translation>إعادة التعيين إلى الخيار المفضل</translation>
    </message>
</context>
<context>
    <name>ResetItemRanking</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="-69"/>
        <source>Ranking was successfully reset</source>
        <translation>أُعيد تعيين الترتيب بنجاح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Unable to reset ranking</source>
        <translation>تعذّرت إعادة تعيين الترتيب</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You will have to rebuild search history for this item in order for it to reappear on top of the root search results.</source>
        <translation>سيلزم إعادة بناء سجل البحث لهذا العنصر حتى يعود إلى أعلى نتائج البحث الرئيسي.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset</source>
        <translation>إعادة تعيين</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reset ranking</source>
        <translation>إعادة تعيين الترتيب</translation>
    </message>
</context>
<context>
    <name>RevealFileInFolderAction</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="+31"/>
        <source>Show in file browser</source>
        <translation>إظهار في مدير الملفات</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to open folder</source>
        <translation>تعذّر فتح المجلد</translation>
    </message>
</context>
<context>
    <name>RootAiCommandItem</name>
    <message>
        <location filename="../src/root-search/ai-commands/ai-command-root-provider.cpp" line="-40"/>
        <location line="+3"/>
        <source>AI Command</source>
        <translation>أمر ذكاء اصطناعي</translation>
    </message>
</context>
<context>
    <name>RootCalculatorSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="+175"/>
        <source>Copy unformatted answer</source>
        <translation>نسخ الناتج دون تنسيق</translation>
    </message>
    <message>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="+89"/>
        <source>Calculator</source>
        <translation>الآلة الحاسبة</translation>
    </message>
</context>
<context>
    <name>RootFallbackSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="+259"/>
        <source>Use &quot;%1&quot; with...</source>
        <translation>استخدام &quot;%1&quot; مع...</translation>
    </message>
</context>
<context>
    <name>RootFavoritesSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="+67"/>
        <source>Favorites</source>
        <translation>المفضلة</translation>
    </message>
</context>
<context>
    <name>RootFilesSection</name>
    <message>
        <location line="+52"/>
        <source>Files</source>
        <translation>الملفات</translation>
    </message>
</context>
<context>
    <name>RootLinkSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="-311"/>
        <source>Open in %1</source>
        <translation>فتح في %1</translation>
    </message>
    <message>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="-141"/>
        <source>Link</source>
        <translation>رابط</translation>
    </message>
</context>
<context>
    <name>RootNewsSection</name>
    <message>
        <location line="+66"/>
        <source>What&apos;s New</source>
        <translation>ما الجديد</translation>
    </message>
</context>
<context>
    <name>RootResultsSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="+204"/>
        <source>Suggestions</source>
        <translation>اقتراحات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Results (%1)</source>
        <translation>النتائج (%1)</translation>
    </message>
</context>
<context>
    <name>RootSearchActionGenerator</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="+71"/>
        <source>Copy ID</source>
        <translation>نسخ المعرّف</translation>
    </message>
</context>
<context>
    <name>RootShortcutItem</name>
    <message>
        <location filename="../src/root-search/shortcuts/shortcut-root-provider.cpp" line="+70"/>
        <location line="+11"/>
        <source>Shortcut</source>
        <translation>اختصار</translation>
    </message>
</context>
<context>
    <name>RootUpdateSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="-137"/>
        <source>Vicinae %1 is available</source>
        <translation>يتوفر Vicinae %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>You are running %1</source>
        <translation>الإصدار الحالي %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="-21"/>
        <source>Update</source>
        <translation>تحديث</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>View Release Notes</source>
        <translation>عرض ملاحظات الإصدار</translation>
    </message>
</context>
<context>
    <name>RootViewHost</name>
    <message>
        <location filename="../src/builtins/root/root-view-host.hpp" line="+15"/>
        <source>Search for anything...</source>
        <translation>ابحث عن أي شيء...</translation>
    </message>
</context>
<context>
    <name>RunAppleShortcutAction</name>
    <message>
        <location filename="../src/root-search/apple-shortcuts/apple-shortcut-root-provider.cpp" line="-29"/>
        <source>Run Shortcut</source>
        <translation>تشغيل الاختصار</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to start shortcut</source>
        <translation>تعذّر تشغيل الاختصار</translation>
    </message>
</context>
<context>
    <name>RunExecutableAction</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="+50"/>
        <source>Run executable</source>
        <translation>تشغيل الملف التنفيذي</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to give executable permission</source>
        <translation>تعذّر منح إذن التنفيذ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to start executable</source>
        <translation>تعذّر تشغيل الملف التنفيذي</translation>
    </message>
</context>
<context>
    <name>SaveAsAction</name>
    <message>
        <location filename="../src/actions/save-as-action.cpp" line="+36"/>
        <source>Save as…</source>
        <translation>حفظ باسم…</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Saved %1</source>
        <translation>حُفظ %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to save %1</source>
        <translation>تعذّر حفظ %1</translation>
    </message>
</context>
<context>
    <name>SaveFileFallback</name>
    <message>
        <location filename="../src/ui/qml/launcher/SaveFileFallback.qml" line="+8"/>
        <source>Save as</source>
        <translation>حفظ باسم</translation>
    </message>
</context>
<context>
    <name>ScreenshotActions</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshot-actions.cpp" line="+15"/>
        <source>Refresh</source>
        <translation>تحديث</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cannot paste</source>
        <translation>تعذّر اللصق</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Allow Accessibility access to paste into other apps.</source>
        <translation>اسمح بإذن تسهيلات الاستخدام للصق في التطبيقات الأخرى.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not read recording</source>
        <translation>تعذّرت قراءة التسجيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not read screenshot</source>
        <translation>تعذّرت قراءة لقطة الشاشة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The file may have been moved or deleted.</source>
        <translation>ربما نُقل الملف أو حُذف.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Could not paste recording</source>
        <translation>تعذّر لصق التسجيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not paste screenshot</source>
        <translation>تعذّر لصق لقطة الشاشة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recording copied</source>
        <translation>نُسخ التسجيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Screenshot copied</source>
        <translation>نُسخت لقطة الشاشة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not copy recording</source>
        <translation>تعذّر نسخ التسجيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not copy screenshot</source>
        <translation>تعذّر نسخ لقطة الشاشة</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>No saved screenshots found</source>
        <translation>لم يُعثر على لقطات شاشة محفوظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Take a screenshot and save it to a file first.</source>
        <translation>التقط لقطة شاشة واحفظها في ملف أولًا.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Refreshing...</source>
        <translation>جارٍ التحديث...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not refresh all screenshots and recordings</source>
        <translation>تعذّر تحديث كل لقطات الشاشة والتسجيلات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Refreshed</source>
        <translation>تم التحديث</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Paste Recording</source>
        <translation>لصق التسجيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Paste Screenshot</source>
        <translation>لصق لقطة الشاشة</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy Recording</source>
        <translation>نسخ التسجيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy Screenshot</source>
        <translation>نسخ لقطة الشاشة</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Recording</source>
        <translation>فتح التسجيل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Open Screenshot</source>
        <translation>فتح لقطة الشاشة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not open file</source>
        <translation>تعذّر فتح الملف</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Show in Finder</source>
        <translation>إظهار في Finder</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show in File Browser</source>
        <translation>إظهار في مدير الملفات</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not show file in file browser</source>
        <translation>تعذّر إظهار الملف في مدير الملفات</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy File Path</source>
        <translation>نسخ مسار الملف</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move to Trash</source>
        <translation>نقل إلى سلة المهملات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>File moved to Trash</source>
        <translation>نُقل الملف إلى سلة المهملات</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not move file to Trash</source>
        <translation>تعذّر نقل الملف إلى سلة المهملات</translation>
    </message>
</context>
<context>
    <name>ScreenshotGridModel</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshot-grid-model.cpp" line="+80"/>
        <source>Today</source>
        <translation>اليوم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yesterday</source>
        <translation>أمس</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Older</source>
        <translation>أقدم</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search Results</source>
        <translation>نتائج البحث</translation>
    </message>
</context>
<context>
    <name>ScreenshotGridSource</name>
    <message>
        <location line="-79"/>
        <source>Screen Recording</source>
        <translation>تسجيل الشاشة</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Recording · %1</source>
        <translation>تسجيل · %1</translation>
    </message>
</context>
<context>
    <name>ScreenshotsExtension</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-extension.hpp" line="+17"/>
        <source>Screenshots</source>
        <translation>لقطات الشاشة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search and share saved screenshots and screen recordings.</source>
        <translation>البحث في لقطات الشاشة وتسجيلات الشاشة المحفوظة ومشاركتها.</translation>
    </message>
</context>
<context>
    <name>ScreenshotsView</name>
    <message>
        <location filename="../src/ui/qml/views/ScreenshotsView.qml" line="+10"/>
        <source>No screenshots or recordings found</source>
        <translation>لم يُعثر على لقطات شاشة أو تسجيلات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a screenshot or screen recording to a file, or try another search.</source>
        <translation>احفظ لقطة شاشة أو تسجيل شاشة في ملف، أو جرّب بحثًا آخر.</translation>
    </message>
</context>
<context>
    <name>ScreenshotsViewHost</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-view-host.cpp" line="+13"/>
        <source>Search screenshots and recordings...</source>
        <translation>البحث في لقطات الشاشة والتسجيلات...</translation>
    </message>
</context>
<context>
    <name>ScriptExecutorViewHost</name>
    <message>
        <location filename="../src/script/script-executor-view-host.cpp" line="+79"/>
        <source>Script execution failed: %1</source>
        <translation>فشل تنفيذ السكربت: %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Running... (%1s ago)</source>
        <translation>قيد التشغيل... (منذ %1 ث)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Done in %1s (exit=%2)</source>
        <translation>اكتمل خلال %1 ث (رمز الخروج=%2)</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+9"/>
        <source>Script process killed</source>
        <translation>تم إنهاء عملية السكربت</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Running...</source>
        <translation>قيد التشغيل...</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Kill process</source>
        <translation>إنهاء العملية</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run script again</source>
        <translation>تشغيل السكربت مجددًا</translation>
    </message>
</context>
<context>
    <name>ScriptPreferences</name>
    <message>
        <location filename="../src/root-search/scripts/script-root-provider.hpp" line="+137"/>
        <source>Custom directories</source>
        <translation>مجلدات مخصصة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Additional list of directories to source scripts from. These directories always take precedence over the default system ones</source>
        <translation>قائمة إضافية بالمجلدات التي تُحمَّل منها السكربتات. لهذه المجلدات الأولوية دائمًا على مجلدات النظام الافتراضية</translation>
    </message>
</context>
<context>
    <name>ScriptRootItem</name>
    <message>
        <location line="-112"/>
        <location line="+87"/>
        <source>Script</source>
        <translation>سكربت</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Mode</source>
        <translation>الوضع</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Path</source>
        <translation>المسار</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Author</source>
        <translation>المؤلف</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open script directory</source>
        <translation>فتح مجلد السكربت</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy path to script</source>
        <translation>نسخ مسار السكربت</translation>
    </message>
</context>
<context>
    <name>ScriptRootProvider</name>
    <message>
        <location line="+64"/>
        <source>Script Commands</source>
        <translation>أوامر السكربتات</translation>
    </message>
</context>
<context>
    <name>SearchBar</name>
    <message>
        <location filename="../src/ui/qml/launcher/SearchBar.qml" line="+368"/>
        <source>Ask AI</source>
        <translation>اسأل الذكاء الاصطناعي</translation>
    </message>
</context>
<context>
    <name>SearchBrowserBookmarksCommand</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="+31"/>
        <source>Search Browser Bookmarks</source>
        <translation>البحث في الإشارات المرجعية للمتصفح</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search bookmarks from all connected browsers</source>
        <translation>البحث في الإشارات المرجعية من جميع المتصفحات المتصلة</translation>
    </message>
</context>
<context>
    <name>SearchBrowserHistoryCommand</name>
    <message>
        <location line="+15"/>
        <source>Search Browser History</source>
        <translation>البحث في سجل المتصفح</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search browsing history from all connected browsers</source>
        <translation>البحث في سجل التصفح من جميع المتصفحات المتصلة</translation>
    </message>
</context>
<context>
    <name>SearchBrowserTabsCommand</name>
    <message>
        <location line="-33"/>
        <source>Search Browser Tabs</source>
        <translation>البحث في علامات تبويب المتصفح</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search tabs from all connected browsers</source>
        <translation>البحث في علامات التبويب من جميع المتصفحات المتصلة</translation>
    </message>
</context>
<context>
    <name>SearchEmojiCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/search-emoji-command.hpp" line="+16"/>
        <source>Search Emojis &amp; Symbols</source>
        <translation>البحث في الرموز التعبيرية والرموز</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search for any emoji or symbol</source>
        <translation>البحث عن أي رمز تعبيري أو رمز</translation>
    </message>
</context>
<context>
    <name>SearchEmojiGridSource</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.hpp" line="-20"/>
        <source>Results (%1)</source>
        <translation>النتائج (%1)</translation>
    </message>
</context>
<context>
    <name>SearchFilesCommand</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="-34"/>
        <source>Search Files</source>
        <translation>البحث في الملفات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search files on your system</source>
        <translation>البحث عن الملفات على النظام</translation>
    </message>
</context>
<context>
    <name>SearchFilesView</name>
    <message>
        <location filename="../src/ui/qml/views/SearchFilesView.qml" line="+37"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Path</source>
        <translation>المسار</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Type</source>
        <translation>النوع</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Last modified</source>
        <translation>آخر تعديل</translation>
    </message>
</context>
<context>
    <name>SearchFilesViewHost</name>
    <message>
        <location filename="../src/builtins/file/search-files-view-host.cpp" line="+55"/>
        <source>Search for files...</source>
        <translation>البحث عن ملفات...</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+4"/>
        <source>Direct file path</source>
        <translation>مسار ملف مباشر</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Recently Accessed</source>
        <translation>تم الوصول إليها مؤخرًا</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Recently Modified</source>
        <translation>عُدّلت مؤخرًا</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Results</source>
        <translation>النتائج</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>All</source>
        <translation>الكل</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Other</source>
        <translation>أخرى</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Directories</source>
        <translation>المجلدات</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Images</source>
        <translation>الصور</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Videos</source>
        <translation>مقاطع الفيديو</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Audio</source>
        <translation>الصوتيات</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Documents</source>
        <translation>المستندات</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Archives</source>
        <translation>الملفات المضغوطة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Applications</source>
        <translation>التطبيقات</translation>
    </message>
</context>
<context>
    <name>SearchMenuBarCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/search-menu-bar-command.hpp" line="+11"/>
        <source>Search Menu Bar Items</source>
        <translation>البحث في عناصر شريط القوائم</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search and run menu bar items of the frontmost application</source>
        <translation>البحث في عناصر شريط القوائم للتطبيق النشط وتشغيلها</translation>
    </message>
</context>
<context>
    <name>SearchNotesCommand</name>
    <message>
        <location filename="../src/builtins/notes/notes-extension.hpp" line="-54"/>
        <source>Search Notes</source>
        <translation>البحث في الملاحظات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find, edit, and manage your notes.</source>
        <translation>العثور على الملاحظات وتعديلها وإدارتها.</translation>
    </message>
</context>
<context>
    <name>SearchScreenshotsCommand</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-extension.hpp" line="-38"/>
        <source>Search Screenshots</source>
        <translation>البحث في لقطات الشاشة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search and share saved screenshots and screen recordings.</source>
        <translation>البحث في لقطات الشاشة وتسجيلات الشاشة المحفوظة ومشاركتها.</translation>
    </message>
</context>
<context>
    <name>SearchTrayCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/search-tray-command.hpp" line="+10"/>
        <source>Search Tray</source>
        <translation>البحث في شريط النظام</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse system tray items and trigger their menu actions</source>
        <translation>تصفح عناصر شريط النظام وتشغيل إجراءات قوائمها</translation>
    </message>
</context>
<context>
    <name>SearchTrayViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/search-tray-view-host.hpp" line="+122"/>
        <source>Search tray items...</source>
        <translation>البحث في عناصر شريط النظام...</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Attention</source>
        <translation>تتطلب الانتباه</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Browse Menu</source>
        <translation>تصفح القائمة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Activate</source>
        <translation>تنشيط</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Secondary Activate</source>
        <translation>تنشيط ثانوي</translation>
    </message>
</context>
<context>
    <name>SelectionToolbar</name>
    <message>
        <location filename="../../lib/markdown-editor/SelectionToolbar.qml" line="+23"/>
        <source>Text formatting</source>
        <translation>تنسيق النص</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Heading</source>
        <translation>عنوان</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Bold</source>
        <translation>عريض</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Italic</source>
        <translation>مائل</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Strikethrough</source>
        <translation>يتوسطه خط</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Link</source>
        <translation>رابط</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Inline Code</source>
        <translation>شيفرة ضمن السطر</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Code Block</source>
        <translation>كتلة شيفرة</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Bulleted List</source>
        <translation>قائمة نقطية</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Numbered List</source>
        <translation>قائمة مرقّمة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Task List</source>
        <translation>قائمة مهام</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Quote</source>
        <translation>اقتباس</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Heading %1</source>
        <translation>عنوان %1</translation>
    </message>
</context>
<context>
    <name>SetAppFont</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="-15"/>
        <source>Set as vicinae font</source>
        <translation>تعيين كخط Vicinae</translation>
    </message>
</context>
<context>
    <name>SetDefaultBrowser</name>
    <message>
        <location filename="../src/builtins/system/system-extension.hpp" line="+119"/>
        <source>Set Default Browser</source>
        <translation>تعيين المتصفح الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the default system web browser</source>
        <translation>تغيير متصفح الويب الافتراضي للنظام</translation>
    </message>
</context>
<context>
    <name>SetDefaultBrowserViewHost</name>
    <message>
        <location filename="../src/builtins/system/set-default-browser-view-host.hpp" line="+22"/>
        <source>Select a web browser...</source>
        <translation>اختر متصفح ويب...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Available web browsers</source>
        <translation>متصفحات الويب المتاحة</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Set as default browser</source>
        <translation>تعيين كمتصفح افتراضي</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Default browser changed</source>
        <translation>تم تغيير المتصفح الافتراضي</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to set default browser</source>
        <translation>تعذّر تعيين المتصفح الافتراضي</translation>
    </message>
</context>
<context>
    <name>SetDefaultTerminal</name>
    <message>
        <location filename="../src/builtins/system/system-extension.hpp" line="-11"/>
        <source>Set Default Terminal</source>
        <translation>تعيين الطرفية الافتراضية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the default system terminal</source>
        <translation>تغيير الطرفية الافتراضية للنظام</translation>
    </message>
</context>
<context>
    <name>SetRootItemAliasAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="-34"/>
        <source>Set alias</source>
        <translation>تعيين اسم مستعار</translation>
    </message>
</context>
<context>
    <name>SetRootItemShortcutAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="+103"/>
        <source>Set Global Shortcut</source>
        <translation>تعيين اختصار عام</translation>
    </message>
</context>
<context>
    <name>SetThemeAction</name>
    <message>
        <location filename="../src/actions/theme-actions.cpp" line="+11"/>
        <source>Theme successfully updated</source>
        <translation>تم تحديث السمة بنجاح</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Set theme</source>
        <translation>تعيين السمة</translation>
    </message>
</context>
<context>
    <name>SetThemeCommand</name>
    <message>
        <location filename="../src/builtins/theme/set-theme-command.hpp" line="+9"/>
        <source>Set Theme</source>
        <translation>تعيين السمة</translation>
    </message>
</context>
<context>
    <name>SetVolumeCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+111"/>
        <source>Set Volume to %1%</source>
        <translation>ضبط مستوى الصوت على %1%</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Set system volume to %1%</source>
        <translation>ضبط مستوى صوت النظام على %1%</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to set volume</source>
        <translation>تعذّر ضبط مستوى الصوت</translation>
    </message>
</context>
<context>
    <name>SetWallpaperAction</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="-55"/>
        <source>Set as wallpaper</source>
        <translation>تعيين كخلفية للشاشة</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Wallpaper set</source>
        <translation>تم تعيين خلفية الشاشة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to set wallpaper</source>
        <translation>تعذّر تعيين خلفية الشاشة</translation>
    </message>
</context>
<context>
    <name>SettingsPreferenceForm</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsPreferenceForm.qml" line="+105"/>
        <source>Edit</source>
        <translation>تعديل</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>Select an app…</source>
        <translation>اختر تطبيقًا…</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Add app…</source>
        <translation>إضافة تطبيق…</translation>
    </message>
</context>
<context>
    <name>SettingsSidebar</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsSidebar.qml" line="+132"/>
        <source>Search...</source>
        <translation>بحث...</translation>
    </message>
</context>
<context>
    <name>SettingsSidebarModel</name>
    <message>
        <location filename="../src/ui/settings/settings-sidebar-model.cpp" line="+94"/>
        <source>General</source>
        <translation>عام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Appearance</source>
        <translation>المظهر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keybindings</source>
        <translation>اختصارات لوحة المفاتيح</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Advanced</source>
        <translation>متقدم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>About</source>
        <translation>حول</translation>
    </message>
</context>
<context>
    <name>SettingsSubpageRow</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsSubpageRow.qml" line="+16"/>
        <source>Manage</source>
        <translation>إدارة</translation>
    </message>
</context>
<context>
    <name>SettingsWindow</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsWindow.qml" line="+13"/>
        <source>General</source>
        <translation>عام</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Appearance</source>
        <translation>المظهر</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keybindings</source>
        <translation>اختصارات لوحة المفاتيح</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Advanced</source>
        <translation>متقدم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>About</source>
        <translation>حول</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Vicinae Settings</source>
        <translation>إعدادات Vicinae</translation>
    </message>
    <message>
        <location line="+186"/>
        <source>Imported from Raycast</source>
        <translation>مستوردة من Raycast</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>From the Vicinae store</source>
        <translation>من متجر Vicinae</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Locally installed extension</source>
        <translation>إضافة مثبّتة محليًا</translation>
    </message>
</context>
<context>
    <name>ShortcutExtension</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-extension.hpp" line="+11"/>
        <source>Manage Shortcuts</source>
        <translation>إدارة الاختصارات</translation>
    </message>
</context>
<context>
    <name>ShortcutField</name>
    <message>
        <location filename="../src/ui/qml/form/ShortcutField.qml" line="+16"/>
        <source>Record shortcut</source>
        <translation>تسجيل اختصار</translation>
    </message>
</context>
<context>
    <name>ShortcutFormView</name>
    <message>
        <location filename="../src/ui/qml/views/ShortcutFormView.qml" line="+15"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Shortcut Name</source>
        <translation>اسم الاختصار</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The URL that will be opened by the specified app. You can make it dynamic by using placeholders such as {argument}.</source>
        <translation>عنوان URL الذي سيفتحه التطبيق المحدد. يمكن جعله ديناميكيًا باستخدام عناصر نائبة مثل {argument}.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open with</source>
        <translation>فتح باستخدام</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Icon</source>
        <translation>الأيقونة</translation>
    </message>
</context>
<context>
    <name>ShortcutFormViewHost</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-form-view-host.cpp" line="+46"/>
        <source>Submit</source>
        <translation>إرسال</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Copy of %1</source>
        <translation>نسخة من %1</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>تعديل &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Duplicate &quot;%1&quot;</source>
        <translation>تكرار &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+109"/>
        <location line="+43"/>
        <source>Default</source>
        <translation>افتراضي</translation>
    </message>
    <message>
        <location line="-136"/>
        <source>Selected Text</source>
        <translation>النص المحدد</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clipboard Text</source>
        <translation>نص الحافظة</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Argument</source>
        <translation>وسيط</translation>
    </message>
    <message>
        <location line="+25"/>
        <location line="+5"/>
        <location line="+5"/>
        <source>Required</source>
        <translation>مطلوب</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Validation failed</source>
        <translation>فشل التحقق</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to update shortcut</source>
        <translation>تعذّر تحديث الاختصار</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Shortcut updated</source>
        <translation>تم تحديث الاختصار</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to create shortcut</source>
        <translation>تعذّر إنشاء الاختصار</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Shortcut created</source>
        <translation>تم إنشاء الاختصار</translation>
    </message>
</context>
<context>
    <name>ShortcutRecorderCapture</name>
    <message>
        <location filename="../src/ui/qml/form/ShortcutRecorderCapture.qml" line="+28"/>
        <location line="+14"/>
        <location line="+81"/>
        <source>Recording...</source>
        <translation>جارٍ التسجيل...</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Keybind updated</source>
        <translation>تم تحديث اختصار لوحة المفاتيح</translation>
    </message>
</context>
<context>
    <name>ShortcutRecorderPanel</name>
    <message>
        <location filename="../src/ui/qml/actions/ShortcutRecorderPanel.qml" line="+108"/>
        <source>Press Backspace to remove the current shortcut</source>
        <translation>اضغط Backspace لإزالة الاختصار الحالي</translation>
    </message>
</context>
<context>
    <name>ShortcutRootProvider</name>
    <message>
        <location filename="../src/root-search/shortcuts/shortcut-root-provider.cpp" line="+42"/>
        <source>Shortcuts</source>
        <translation>الاختصارات</translation>
    </message>
</context>
<context>
    <name>ShortcutsSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/ShortcutsSettingsPage.qml" line="+61"/>
        <source>Keybindings</source>
        <translation>اختصارات لوحة المفاتيح</translation>
    </message>
    <message>
        <location line="+78"/>
        <source>Record Shortcut</source>
        <translation>تسجيل اختصار</translation>
    </message>
</context>
<context>
    <name>SkipUpdateVersionAction</name>
    <message>
        <location filename="../src/services/update/update-service.cpp" line="+8"/>
        <source>Skip This Version</source>
        <translation>تخطي هذا الإصدار</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Skipped %1</source>
        <translation>تم تخطي %1</translation>
    </message>
</context>
<context>
    <name>SleepCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+94"/>
        <source>Put System to Sleep</source>
        <translation>إدخال النظام في وضع السكون</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put system to sleep</source>
        <translation>إدخال النظام في وضع السكون</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>System can&apos;t sleep</source>
        <translation>لا يمكن للنظام الدخول في السكون</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to sleep</source>
        <translation>تعذّر الدخول في السكون</translation>
    </message>
</context>
<context>
    <name>SnippetDatabase</name>
    <message>
        <location filename="../src/services/snippet/snippet-db.cpp" line="+76"/>
        <location line="+87"/>
        <source>keyword already assigned to &quot;%1&quot;</source>
        <translation>الكلمة المفتاحية مُسندة بالفعل إلى &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="-80"/>
        <location line="+87"/>
        <source>voice phrase already assigned to &quot;%1&quot;</source>
        <translation>العبارة الصوتية مُسندة بالفعل إلى &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="-72"/>
        <source>No snippet with that ID</source>
        <translation>لا يوجد مقتطف بهذا المعرّف</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No such snippet</source>
        <translation>المقتطف غير موجود</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Snippet limit reached (%1)</source>
        <translation>تم بلوغ الحد الأقصى للمقتطفات (%1)</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Failed to save snippets on disk: %1</source>
        <translation>تعذّر حفظ المقتطفات على القرص: %1</translation>
    </message>
</context>
<context>
    <name>SnippetExtension</name>
    <message>
        <location filename="../src/builtins/snippet/snippet-extension.hpp" line="+59"/>
        <source>Snippets</source>
        <translation>المقتطفات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Text expansion and snippet management</source>
        <translation>توسيع النصوص وإدارة المقتطفات</translation>
    </message>
</context>
<context>
    <name>SnippetFormView</name>
    <message>
        <location filename="../src/ui/qml/views/SnippetFormView.qml" line="+29"/>
        <source>Title</source>
        <translation>العنوان</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Euro symbol</source>
        <translation>رمز اليورو</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Content</source>
        <translation>المحتوى</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You can use {dynamic placeholders} to make the content dynamic: &lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;learn more&lt;/a&gt;.</source>
        <translation>يمكن استخدام {dynamic placeholders} لجعل المحتوى ديناميكيًا: &lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;معرفة المزيد&lt;/a&gt;.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Keyword</source>
        <translation>الكلمة المفتاحية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Typing this keyword anywhere will result in it being replaced by the content of the snippet.</source>
        <translation>عند كتابة هذه الكلمة المفتاحية في أي مكان، سيُستبدل بها محتوى المقتطف.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The snippet server is not running. Keyword expansion is unavailable. &lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;Learn more&lt;/a&gt;.</source>
        <translation>خادم المقتطفات لا يعمل، لذا توسيع الكلمات المفتاحية غير متاح. &lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;معرفة المزيد&lt;/a&gt;.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>If a keyword is typed, it will only be expanded after space or punctuation.</source>
        <translation>عند كتابة الكلمة المفتاحية، لن تُوسَّع إلا بعد مسافة أو علامة ترقيم.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Expand as word</source>
        <translation>التوسيع ككلمة كاملة</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Voice phrase</source>
        <translation>العبارة الصوتية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Dictating exactly this phrase inserts the snippet instead.</source>
        <translation>إملاء هذه العبارة حرفيًا يُدرج المقتطف بدلًا منها.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>euro symbol</source>
        <translation>رمز اليورو</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Applications</source>
        <translation>التطبيقات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Restrict the keyword and voice phrase to specific applications. By default, they work everywhere.</source>
        <translation>قصر الكلمة المفتاحية والعبارة الصوتية على تطبيقات محددة. افتراضيًا، تعملان في كل مكان.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>+ Add app…</source>
        <translation>+ إضافة تطبيق…</translation>
    </message>
</context>
<context>
    <name>SnippetFormViewHost</name>
    <message>
        <location filename="../src/builtins/snippet/snippet-form-view-host.cpp" line="+33"/>
        <source>Submit</source>
        <translation>إرسال</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Copy of %1</source>
        <translation>نسخة من %1</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>تعديل &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Duplicate &quot;%1&quot;</source>
        <translation>تكرار &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>2 chars min.</source>
        <translation>حرفان على الأقل.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Content should not be empty</source>
        <translation>يجب ألا يكون المحتوى فارغًا</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Only one {cursor} placeholder is allowed</source>
        <translation>يُسمح بعنصر نائب {cursor} واحد فقط</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Must contain a letter or a number</source>
        <translation>يجب أن تحتوي على حرف أو رقم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Already used by &quot;%1&quot;</source>
        <translation>مستخدمة بالفعل في &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Validation failed</source>
        <translation>فشل التحقق</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Snippet updated</source>
        <translation>تم تحديث المقتطف</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Snippet successfully created</source>
        <translation>تم إنشاء المقتطف بنجاح</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cursor Position</source>
        <translation>موضع المؤشر</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clipboard Text</source>
        <translation>نص الحافظة</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Date</source>
        <translation>التاريخ</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Argument</source>
        <translation>وسيط</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>PowerShell Command</source>
        <translation>أمر PowerShell</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Shell Command</source>
        <translation>أمر Shell</translation>
    </message>
</context>
<context>
    <name>SnippetPreferences</name>
    <message>
        <location filename="../src/builtins/snippet/snippet-extension.hpp" line="-35"/>
        <source>Expansion</source>
        <translation>التوسيع</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enable automatic snippet expansion when triggers are typed</source>
        <translation>تفعيل التوسيع التلقائي للمقتطفات عند كتابة الكلمات المفتاحية</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Undo</source>
        <translation>تراجع</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Press backspace immediately after expansion to undo and restore the trigger text</source>
        <translation>الضغط على Backspace مباشرة بعد التوسيع للتراجع واستعادة النص الأصلي</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keyboard layout</source>
        <translation>تخطيط لوحة المفاتيح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>XKB layout used for trigger detection (e.g. &quot;us&quot;, &quot;fr&quot;). Leave empty for system default.</source>
        <translation>تخطيط XKB المستخدم لاكتشاف الكلمات المفتاحية (مثل &quot;us&quot; و&quot;fr&quot;). اتركه فارغًا لاستخدام الافتراضي للنظام.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pre-paste delay (ms)</source>
        <translation>التأخير قبل اللصق (ms)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delay between setting clipboard and injecting paste shortcut. Increase if expansions paste empty on slow compositors.</source>
        <translation>المهلة بين تعيين الحافظة وإرسال اختصار اللصق. زِدها إذا كان التوسيع يلصق نصًا فارغًا على المركّبات البطيئة.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Key injection delay (ms)</source>
        <translation>تأخير إرسال المفاتيح (ms)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delay between injected key events. Increase if expansions produce missing or garbled characters on slow compositors.</source>
        <translation>المهلة بين أحداث المفاتيح المُرسلة. زِدها إذا كان التوسيع ينتج أحرفًا ناقصة أو مشوّهة على المركّبات البطيئة.</translation>
    </message>
</context>
<context>
    <name>SoftRebootCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-99"/>
        <source>Soft Reboot System</source>
        <translation>إعادة تشغيل مرنة للنظام</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Soft reboot the system, which usually means only userspace is rebooted.</source>
        <translation>إعادة تشغيل مرنة للنظام، وتعني عادةً إعادة تشغيل مساحة المستخدم فقط.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System can&apos;t soft reboot</source>
        <translation>لا يمكن للنظام إجراء إعادة تشغيل مرنة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to soft reboot</source>
        <translation>تعذّرت إعادة التشغيل المرنة</translation>
    </message>
</context>
<context>
    <name>SponsorVicinaeCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-118"/>
        <source>Donate to Vicinae</source>
        <translation>التبرع لـ Vicinae</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open link to Vicinae&apos;s GitHub sponsor page</source>
        <translation>فتح رابط صفحة رعاية Vicinae على GitHub</translation>
    </message>
</context>
<context>
    <name>StoreDetailView</name>
    <message>
        <location filename="../src/ui/qml/views/StoreDetailView.qml" line="+208"/>
        <source>Installed</source>
        <translation>مثبّتة</translation>
    </message>
    <message>
        <location line="+171"/>
        <source>Description</source>
        <translation>الوصف</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Commands</source>
        <translation>الأوامر</translation>
    </message>
    <message>
        <location line="+78"/>
        <source>Open README</source>
        <translation>فتح README</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Last update</source>
        <translation>آخر تحديث</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Contributors</source>
        <translation>المساهمون</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Categories</source>
        <translation>الفئات</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Source Code</source>
        <translation>الشيفرة المصدرية</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>View Code</source>
        <translation>عرض الشيفرة</translation>
    </message>
</context>
<context>
    <name>StoreIntroPreferences</name>
    <message>
        <location filename="../src/builtins/vicinae/store-intro-preferences.hpp" line="+12"/>
        <source>Always show intro</source>
        <translation>إظهار المقدمة دائمًا</translation>
    </message>
</context>
<context>
    <name>SuspendCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+36"/>
        <source>Suspend System</source>
        <translation>تعليق النظام</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Suspend the system to RAM. Unlike hibernation, this does not turn the computer off and will break on power loss.</source>
        <translation>تعليق النظام إلى الذاكرة RAM. بخلاف الإسبات، لا يُطفئ هذا الحاسوب وسيتعطل عند انقطاع الطاقة.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System cannot suspend</source>
        <translation>لا يمكن تعليق النظام</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to suspend</source>
        <translation>تعذّر التعليق</translation>
    </message>
</context>
<context>
    <name>SwitchWindowsCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+89"/>
        <source>Switch Windows</source>
        <translation>التبديل بين النوافذ</translation>
    </message>
</context>
<context>
    <name>SwitchWindowsSection</name>
    <message>
        <location filename="../src/builtins/wm/switch-windows-model.cpp" line="+19"/>
        <source>WS %1</source>
        <translation>مساحة العمل %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Window Actions</source>
        <translation>إجراءات النافذة</translation>
    </message>
    <message>
        <location filename="../src/builtins/wm/switch-windows-model.hpp" line="+28"/>
        <source>Open Windows</source>
        <translation>النوافذ المفتوحة</translation>
    </message>
</context>
<context>
    <name>SwitchWindowsViewHost</name>
    <message>
        <location filename="../src/builtins/wm/switch-windows-view-host.cpp" line="+12"/>
        <source>Search open window...</source>
        <translation>البحث في النوافذ المفتوحة...</translation>
    </message>
</context>
<context>
    <name>SwitchWorkspacesCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+11"/>
        <source>Switch Desktops</source>
        <translation>التبديل بين أسطح المكتب</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Switch Workspaces</source>
        <translation>التبديل بين مساحات العمل</translation>
    </message>
</context>
<context>
    <name>SwitchWorkspacesSection</name>
    <message>
        <location filename="../src/builtins/wm/switch-workspaces-model.hpp" line="+47"/>
        <source>%1</source>
        <translation>%1</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n window(s)</source>
        <translation>
            <numerusform>لا توجد نوافذ</numerusform>
            <numerusform>نافذة واحدة</numerusform>
            <numerusform>نافذتان</numerusform>
            <numerusform>%n نوافذ</numerusform>
            <numerusform>%n نافذةً</numerusform>
            <numerusform>%n نافذة</numerusform>
        </translation>
    </message>
    <message>
        <location line="+0"/>
        <source>empty</source>
        <translation>فارغة</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Switch to desktop</source>
        <translation>التبديل إلى سطح المكتب</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Switch to workspace</source>
        <translation>التبديل إلى مساحة العمل</translation>
    </message>
</context>
<context>
    <name>SwitchWorkspacesViewHost</name>
    <message>
        <location filename="../src/builtins/wm/switch-workspaces-view-host.cpp" line="+13"/>
        <source>Search desktops...</source>
        <translation>البحث في أسطح المكتب...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search workspaces...</source>
        <translation>البحث في مساحات العمل...</translation>
    </message>
    <message>
        <location filename="../src/builtins/wm/switch-workspaces-view-host.hpp" line="+16"/>
        <source>Open Workspaces</source>
        <translation>مساحات العمل المفتوحة</translation>
    </message>
</context>
<context>
    <name>SystemBrowseApps</name>
    <message>
        <location filename="../src/builtins/system/system-extension.hpp" line="-17"/>
        <source>Browse Apps</source>
        <translation>تصفح التطبيقات</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse all applications that are installed on the system</source>
        <translation>تصفح جميع التطبيقات المثبّتة على النظام</translation>
    </message>
</context>
<context>
    <name>SystemExtension</name>
    <message>
        <location line="+39"/>
        <source>System</source>
        <translation>النظام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>System-related commands</source>
        <translation>أوامر متعلقة بالنظام</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bash</source>
        <translation>Bash</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run shell commands on your computer.</source>
        <translation>تشغيل أوامر shell على الحاسوب.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Open</source>
        <translation>فتح</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open files, folders and links with their default application.</source>
        <translation>فتح الملفات والمجلدات والروابط بتطبيقها الافتراضي.</translation>
    </message>
</context>
<context>
    <name>SystemRunCommand</name>
    <message>
        <location line="-126"/>
        <source>Run Terminal Program</source>
        <translation>تشغيل برنامج في الطرفية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run a program in a terminal window</source>
        <translation>تشغيل برنامج في نافذة طرفية</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>command</source>
        <translation>الأمر</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Not a valid executable</source>
        <translation>ليس ملفًا تنفيذيًا صالحًا</translation>
    </message>
</context>
<context>
    <name>SystemRunPreferences</name>
    <message>
        <location filename="../src/builtins/system/system-run-model.hpp" line="-41"/>
        <source>Default Action</source>
        <translation>الإجراء الافتراضي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default action to run on pressing return</source>
        <translation>الإجراء الافتراضي الذي يُنفَّذ عند الضغط على Enter</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run in terminal</source>
        <translation>تشغيل في الطرفية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run in terminal (hold)</source>
        <translation>تشغيل في الطرفية (مع إبقائها مفتوحة)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run directly</source>
        <translation>تشغيل مباشر</translation>
    </message>
</context>
<context>
    <name>SystemRunViewHost</name>
    <message>
        <location filename="../src/builtins/system/system-run-view-host.cpp" line="+19"/>
        <source>Search for a program to execute...</source>
        <translation>البحث عن برنامج لتشغيله...</translation>
    </message>
</context>
<context>
    <name>TextRewrite</name>
    <message>
        <location filename="../src/services/ai/text-rewrite.cpp" line="+28"/>
        <source>The model took too long to respond.</source>
        <translation>استغرق النموذج وقتًا طويلًا للرد.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>The model is not available.</source>
        <translation>النموذج غير متاح.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This model can&apos;t read images.</source>
        <translation>لا يستطيع هذا النموذج قراءة الصور.</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+12"/>
        <source>Could not start the rewrite.</source>
        <translation>تعذّر بدء إعادة الصياغة.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>The model returned an empty response.</source>
        <translation>أعاد النموذج ردًا فارغًا.</translation>
    </message>
</context>
<context>
    <name>ThemeExtension</name>
    <message>
        <location filename="../src/builtins/theme/theme-extension.hpp" line="+9"/>
        <source>Theme</source>
        <translation>السمة</translation>
    </message>
</context>
<context>
    <name>ThemeSection</name>
    <message>
        <location filename="../src/builtins/theme/theme-list-model.cpp" line="+22"/>
        <source>Default theme description</source>
        <translation>وصف افتراضي للسمة</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>Open theme file</source>
        <translation>فتح ملف السمة</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy ID</source>
        <translation>نسخ المعرّف</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy path</source>
        <translation>نسخ المسار</translation>
    </message>
</context>
<context>
    <name>ThemeViewHost</name>
    <message>
        <location filename="../src/builtins/theme/theme-view-host.cpp" line="+22"/>
        <source>Search for a theme...</source>
        <translation>البحث عن سمة...</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Current Theme</source>
        <translation>السمة الحالية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Available Themes</source>
        <translation>السمات المتاحة</translation>
    </message>
</context>
<context>
    <name>ToggleFloatingWindowCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="-54"/>
        <source>Toggle Floating</source>
        <translation>تبديل وضع التعويم</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Active window is not on the current workspace</source>
        <translation>النافذة النشطة ليست في مساحة العمل الحالية</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No window to toggle</source>
        <translation>لا توجد نافذة للتبديل</translation>
    </message>
</context>
<context>
    <name>ToggleFullscreenWindowCommand</name>
    <message>
        <location line="-44"/>
        <source>Toggle Fullscreen</source>
        <translation>تبديل وضع ملء الشاشة</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Active window is not on the current workspace</source>
        <translation>النافذة النشطة ليست في مساحة العمل الحالية</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No window to fullscreen</source>
        <translation>لا توجد نافذة لعرضها بملء الشاشة</translation>
    </message>
</context>
<context>
    <name>ToggleItemAsFavorite</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="-86"/>
        <source>Remove from favorites</source>
        <translation>إزالة من المفضلة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add to favorites</source>
        <translation>إضافة إلى المفضلة</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Successfuly added to favorites</source>
        <translation>تمت الإضافة إلى المفضلة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Successfuly removed from favorites</source>
        <translation>تمت الإزالة من المفضلة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to add to favorites</source>
        <translation>تعذّرت الإضافة إلى المفضلة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove from favorites</source>
        <translation>تعذّرت الإزالة من المفضلة</translation>
    </message>
</context>
<context>
    <name>ToggleMuteCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+11"/>
        <source>Toggle Mute</source>
        <translation>تبديل كتم الصوت</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mute or unmute system audio</source>
        <translation>كتم صوت النظام أو إلغاء كتمه</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed to toggle mute</source>
        <translation>تعذّر تبديل كتم الصوت</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Muted</source>
        <translation>مكتوم</translation>
    </message>
</context>
<context>
    <name>ToggleOverviewCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+34"/>
        <source>Toggle Overview</source>
        <translation>تبديل النظرة العامة</translation>
    </message>
</context>
<context>
    <name>ToolApprovalPanel</name>
    <message>
        <location filename="../src/ui/qml/controls/ToolApprovalPanel.qml" line="+28"/>
        <source>Allow %1 to run?</source>
        <translation>السماح بتشغيل %1؟</translation>
    </message>
    <message>
        <location line="+63"/>
        <source>Deny</source>
        <translation>رفض</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Always Allow</source>
        <translation>السماح دائمًا</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Allow Once</source>
        <translation>السماح مرة واحدة</translation>
    </message>
</context>
<context>
    <name>ToolInvocation</name>
    <message>
        <location filename="../src/ui/qml/controls/ToolInvocation.qml" line="+59"/>
        <source>Show Arguments</source>
        <translation>إظهار الوسائط</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>No output</source>
        <translation>لا توجد مخرجات</translation>
    </message>
</context>
<context>
    <name>ToolInvocationHeader</name>
    <message>
        <location filename="../src/ui/qml/controls/ToolInvocationHeader.qml" line="+27"/>
        <source>Running…</source>
        <translation>قيد التشغيل…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for approval</source>
        <translation>بانتظار الموافقة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Declined</source>
        <translation>مرفوض</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Completed</source>
        <translation>مكتمل</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed</source>
        <translation>فشل</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cancelled</source>
        <translation>ملغى</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Queued</source>
        <translation>في قائمة الانتظار</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>%1 · %2</source>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 — %2 — %3</source>
        <translation>%1 — %2 — %3</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1 — %2</source>
        <translation>%1 — %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Collapse tool details</source>
        <translation>طي تفاصيل الأداة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Expand tool details</source>
        <translation>توسيع تفاصيل الأداة</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>%1
%2</source>
        <translation>%1
%2</translation>
    </message>
</context>
<context>
    <name>ToolSettingsRow</name>
    <message>
        <location filename="../src/ui/qml/settings/ToolSettingsRow.qml" line="+25"/>
        <source>Preferences</source>
        <translation>التفضيلات</translation>
    </message>
</context>
<context>
    <name>TranscribeCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-command.cpp" line="+46"/>
        <source>Could not start recording</source>
        <translation>تعذّر بدء التسجيل</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Could not paste, copied to clipboard</source>
        <translation>تعذّر اللصق، تم النسخ إلى الحافظة</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Allow microphone access</source>
        <translation>السماح بالوصول إلى الميكروفون</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation needs to hear you. Turn on the microphone for Vicinae in System Settings, then try again.</source>
        <translation>يحتاج الإملاء الصوتي إلى سماع صوتك. فعّل الميكروفون لـ Vicinae في إعدادات النظام، ثم أعد المحاولة.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open System Settings</source>
        <translation>فتح إعدادات النظام</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Set up dictation</source>
        <translation>إعداد الإملاء الصوتي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation needs a speech model before it can turn your voice into text. Install one that runs on this machine, or add an AI provider that offers transcription.</source>
        <translation>يحتاج الإملاء الصوتي إلى نموذج كلام لتحويل صوتك إلى نص. ثبّت نموذجًا يعمل على هذا الجهاز، أو أضف مزوّد ذكاء اصطناعي يوفر النسخ الصوتي.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open AI Settings</source>
        <translation>فتح إعدادات الذكاء الاصطناعي</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Choose a transcription model</source>
        <translation>اختيار نموذج للنسخ الصوتي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick the model dictation should use from the dictation settings. You can change it at any time.</source>
        <translation>اختر النموذج الذي يستخدمه الإملاء الصوتي من إعدادات الإملاء. يمكنك تغييره في أي وقت.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open Dictation Settings</source>
        <translation>فتح إعدادات الإملاء الصوتي</translation>
    </message>
    <message>
        <location filename="../src/builtins/dictation/dictation-command.hpp" line="+14"/>
        <source>Dictate</source>
        <translation>إملاء</translation>
    </message>
</context>
<context>
    <name>TranscribeViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/transcribe-view-host.cpp" line="+21"/>
        <location line="+40"/>
        <source>Recording</source>
        <translation>جارٍ التسجيل</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Rewriting</source>
        <translation>جارٍ إعادة الصياغة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Transcribing</source>
        <translation>جارٍ النسخ الصوتي</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Stop &amp; Transcribe</source>
        <translation>إيقاف وتحويل إلى نص</translation>
    </message>
</context>
<context>
    <name>TranscriptionSession</name>
    <message>
        <location filename="../src/services/dictation/transcription-session.cpp" line="+46"/>
        <source>Microphone stopped</source>
        <translation>توقف الميكروفون</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Could not start recording</source>
        <translation>تعذّر بدء التسجيل</translation>
    </message>
    <message>
        <location line="+68"/>
        <location line="+31"/>
        <source>Nothing to transcribe</source>
        <translation>لا يوجد ما يُحوَّل إلى نص</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Transcription failed</source>
        <translation>فشل النسخ الصوتي</translation>
    </message>
</context>
<context>
    <name>TrayMenuViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/search-tray-view-host.hpp" line="-122"/>
        <source>Search menu...</source>
        <translation>البحث في القائمة...</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Trigger</source>
        <translation>تشغيل</translation>
    </message>
</context>
<context>
    <name>TrayService</name>
    <message>
        <location filename="../src/services/tray/tray-service.cpp" line="+10"/>
        <source>Toggle Vicinae</source>
        <translation>إظهار/إخفاء Vicinae</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>About Vicinae</source>
        <translation>حول Vicinae</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Check for Updates…</source>
        <translation>التحقق من وجود تحديثات…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Update Available: %1</source>
        <translation>يتوفر تحديث: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Settings…</source>
        <translation>الإعدادات…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Preferences…</source>
        <translation>التفضيلات…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sponsor Vicinae</source>
        <translation>رعاية Vicinae</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Join the Discord</source>
        <translation>الانضمام إلى Discord</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Follow on X</source>
        <translation>المتابعة على X</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Quit Vicinae</source>
        <translation>إنهاء Vicinae</translation>
    </message>
</context>
<context>
    <name>UninstallAppAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+20"/>
        <source>Uninstall Application</source>
        <translation>إلغاء تثبيت التطبيق</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed to uninstall %1</source>
        <translation>تعذّر إلغاء تثبيت %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Uninstalled %1</source>
        <translation>تم إلغاء تثبيت %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to quit %1</source>
        <translation>تعذّر إنهاء %1</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 did not quit, uninstall cancelled</source>
        <translation>لم يُنهَ %1، وأُلغي إلغاء التثبيت</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>%1 is running. It will be quit and moved to the trash.</source>
        <translation>%1 قيد التشغيل. سيُنهى ويُنقل إلى سلة المهملات.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The application will be moved to the trash.</source>
        <translation>سيُنقل التطبيق إلى سلة المهملات.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Uninstall %1?</source>
        <translation>إلغاء تثبيت %1؟</translation>
    </message>
</context>
<context>
    <name>UninstallExtensionAction</name>
    <message>
        <location filename="../src/actions/extension-actions.cpp" line="+10"/>
        <source>Are you sure?</source>
        <translation>هل أنت متأكد؟</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>All this extension data will be permanently lost. If you just want the extension to not appear in the root search anymore, consider disabling it instead.</source>
        <translation>ستُفقد جميع بيانات هذه الإضافة نهائيًا. إذا كنت تريد فقط ألا تظهر الإضافة في البحث الرئيسي، ففكّر في تعطيلها بدلًا من ذلك.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Uninstall</source>
        <translation>إلغاء التثبيت</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Extension uninstalled</source>
        <translation>تم إلغاء تثبيت الإضافة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to uninstall extension</source>
        <translation>تعذّر إلغاء تثبيت الإضافة</translation>
    </message>
    <message>
        <location filename="../src/actions/extension-actions.hpp" line="+10"/>
        <source>Uninstall Extension</source>
        <translation>إلغاء تثبيت الإضافة</translation>
    </message>
</context>
<context>
    <name>UnpinCalculatorHistoryRecordAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="-23"/>
        <source>Entry unpinned</source>
        <translation>تم إلغاء تثبيت الإدخال</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unpin entry</source>
        <translation>إلغاء تثبيت الإدخال</translation>
    </message>
</context>
<context>
    <name>UnpinEmojiAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="-45"/>
        <source>Unpin emoji</source>
        <translation>إلغاء تثبيت الرمز التعبيري</translation>
    </message>
</context>
<context>
    <name>UpdateService</name>
    <message>
        <location filename="../src/services/update/update-service.cpp" line="-169"/>
        <source>Update installed</source>
        <translation>تم تثبيت التحديث</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Restarting…</source>
        <translation>جارٍ إعادة التشغيل…</translation>
    </message>
    <message>
        <location line="+90"/>
        <source>Downloading Vicinae %1…</source>
        <translation>جارٍ تنزيل Vicinae %1…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Downloading Vicinae %1… %2%</source>
        <translation>جارٍ تنزيل Vicinae %1… %2%</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Installing update…</source>
        <translation>جارٍ تثبيت التحديث…</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Update failed</source>
        <translation>فشل التحديث</translation>
    </message>
</context>
<context>
    <name>VicinaeExtension</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+227"/>
        <source>Read Configuration</source>
        <translation>قراءة الإعدادات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the default and current Vicinae configuration.</source>
        <translation>قراءة إعدادات Vicinae الافتراضية والحالية.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Change Configuration</source>
        <translation>تغيير الإعدادات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change your Vicinae configuration.</source>
        <translation>تغيير إعدادات Vicinae.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Read Themes</source>
        <translation>قراءة السمات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>List installed themes and read the theme file format.</source>
        <translation>عرض السمات المثبّتة وقراءة تنسيق ملف السمة.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Write Theme</source>
        <translation>كتابة سمة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create your own themes. Asks before replacing an existing one.</source>
        <translation>إنشاء سمات خاصة بك. يطلب التأكيد قبل استبدال سمة موجودة.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Set Theme</source>
        <translation>تعيين السمة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Switch the active theme.</source>
        <translation>تبديل السمة النشطة.</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.hpp" line="+11"/>
        <source>General vicinae-related commands.</source>
        <translation>أوامر عامة متعلقة بـ Vicinae.</translation>
    </message>
</context>
<context>
    <name>VicinaeHotkeyGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/vicinae-hotkey-global-shortcut-backend.cpp" line="+79"/>
        <source>Compositor does not support global hotkeys</source>
        <translation>لا يدعم المركّب اختصارات لوحة المفاتيح العامة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unsupported trigger key</source>
        <translation>مفتاح التشغيل غير مدعوم</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Hotkey binding was lost</source>
        <translation>فُقد ربط الاختصار</translation>
    </message>
</context>
<context>
    <name>VicinaeListInstalledExtensionsCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/list-installed-extensions-command.hpp" line="+11"/>
        <source>Show Installed Extensions</source>
        <translation>إظهار الإضافات المثبّتة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show all third-party extensions that have been installed. This includes local extensions as well as extensions downloaded from the stores (vicinae and raycast).</source>
        <translation>إظهار جميع إضافات الجهات الخارجية المثبّتة، بما فيها الإضافات المحلية والإضافات المنزّلة من المتاجر (Vicinae وraycast).</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-command.hpp" line="+15"/>
        <source>Install extensions from the Vicinae store</source>
        <translation>تثبيت الإضافات من متجر Vicinae</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>
# Welcome to the vicinae extension store

The vicinae extension store features community-built extensions that have been approved by our core contributors.

Every extension listed here has its source code available in the [vicinaehq/extensions](https://github.com/vicinaehq/extensions) repository.

If you&apos;re looking to build your own extension, take a look at the [documentation](https://docs.vicinae.com/extensions/introduction). If you think your extension would be a good fit for the store, feel free to submit it!
</source>
        <translation>
# مرحبًا بك في متجر إضافات Vicinae

يضم متجر إضافات Vicinae إضافات من تطوير المجتمع وافق عليها المساهمون الأساسيون لدينا.

الشيفرة المصدرية لكل إضافة مدرجة هنا متاحة في مستودع [vicinaehq/extensions](https://github.com/vicinaehq/extensions).

إذا أردت بناء إضافتك الخاصة، فاطّلع على [التوثيق](https://docs.vicinae.com/extensions/introduction). وإذا رأيت أن إضافتك مناسبة للمتجر، فلا تتردد في إرسالها!
</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Continue to store</source>
        <translation>المتابعة إلى المتجر</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreDetailHost</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-detail-host.cpp" line="+36"/>
        <source>Failed to load extension</source>
        <translation>تعذّر تحميل الإضافة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not fetch extension data from the store.</source>
        <translation>تعذّر جلب بيانات الإضافة من المتجر.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Extension not found</source>
        <translation>لم يُعثر على الإضافة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The extension &quot;%1&quot; could not be found in the store.</source>
        <translation>تعذّر العثور على الإضافة &quot;%1&quot; في المتجر.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Extension Store - %1</source>
        <translation>Extension Store - %1</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>Extension Store</source>
        <translation>Extension Store</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Report issue</source>
        <translation>الإبلاغ عن مشكلة</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreSection</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-model.cpp" line="+42"/>
        <source>Show details</source>
        <translation>إظهار التفاصيل</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-view-host.cpp" line="+26"/>
        <source>Browse Vicinae extensions</source>
        <translation>تصفّح إضافات Vicinae</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Failed to fetch extensions</source>
        <translation>تعذّر جلب الإضافات</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Extensions</source>
        <translation>الإضافات</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Extension Store</source>
        <translation>Extension Store</translation>
    </message>
</context>
<context>
    <name>VocabularyCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="-11"/>
        <source>Vocabulary</source>
        <translation>المفردات</translation>
    </message>
</context>
<context>
    <name>VocabularyFormView</name>
    <message>
        <location filename="../src/ui/qml/views/VocabularyFormView.qml" line="+16"/>
        <source>Word</source>
        <translation>الكلمة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A name, term or acronym you dictate often and want transcribed exactly this way.</source>
        <translation>اسم أو مصطلح أو اختصار تمليه كثيرًا وتريد أن يُكتب بهذا الشكل تمامًا.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Vicinae</source>
        <translation>Vicinae</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Hint</source>
        <translation>تلميح</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Optional. Helps rewrite styles understand this word, such as who a name refers to. Not used for transcription.</source>
        <translation>اختياري. يساعد أنماط إعادة الصياغة على فهم هذه الكلمة، مثل الشخص الذي يشير إليه الاسم. لا يُستخدم في التفريغ النصي.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>A launcher app, often misheard as &quot;Vicinity&quot;</source>
        <translation>تطبيق مشغّل، غالبًا ما يُسمع خطأً على أنه &quot;Vicinity&quot;</translation>
    </message>
</context>
<context>
    <name>VocabularyFormViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/vocabulary-form-view-host.cpp" line="+26"/>
        <source>Edit Word</source>
        <translation>تعديل الكلمة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add Word to Vocabulary</source>
        <translation>إضافة كلمة إلى المفردات</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Save Word</source>
        <translation>حفظ الكلمة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add Word</source>
        <translation>إضافة كلمة</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Enter a word</source>
        <translation>أدخل كلمة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Already in your vocabulary</source>
        <translation>موجودة مسبقًا في المفردات</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Keep the hint under %n character(s)</source>
        <translation>
            <numerusform>يجب أن يكون التلميح أقصر من %n حرف</numerusform>
            <numerusform>يجب أن يكون التلميح أقصر من حرف واحد</numerusform>
            <numerusform>يجب أن يكون التلميح أقصر من حرفين</numerusform>
            <numerusform>يجب أن يكون التلميح أقصر من %n أحرف</numerusform>
            <numerusform>يجب أن يكون التلميح أقصر من %n حرفًا</numerusform>
            <numerusform>يجب أن يكون التلميح أقصر من %n حرف</numerusform>
        </translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Failed to save word</source>
        <translation>تعذّر حفظ الكلمة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Failed to add word</source>
        <translation>تعذّرت إضافة الكلمة</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Word saved</source>
        <translation>حُفظت الكلمة</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Added to vocabulary</source>
        <translation>أُضيفت إلى المفردات</translation>
    </message>
</context>
<context>
    <name>VocabularyViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/vocabulary-view-host.hpp" line="+36"/>
        <source>Search vocabulary...</source>
        <translation>البحث في المفردات...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No words yet</source>
        <translation>لا توجد كلمات بعد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Words you add here help dictation spell them right.</source>
        <translation>تساعد الكلمات التي تضيفها هنا الإملاءَ الصوتي على كتابتها بشكل صحيح.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Words ({count})</source>
        <translation>الكلمات ({count})</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Added %1</source>
        <translation>أُضيفت في %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Edit Word</source>
        <translation>تعديل الكلمة</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Remove Word</source>
        <translation>إزالة الكلمة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove word</source>
        <translation>تعذّرت إزالة الكلمة</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove All Words</source>
        <translation>إزالة جميع الكلمات</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove all words?</source>
        <translation>إزالة جميع الكلمات؟</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your whole vocabulary will be lost forever.</source>
        <translation>ستُفقد جميع المفردات نهائيًا.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all</source>
        <translation>إزالة الكل</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Vocabulary cleared</source>
        <translation>مُسحت المفردات</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Add Word</source>
        <translation>إضافة كلمة</translation>
    </message>
</context>
<context>
    <name>VolumeDownCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="-74"/>
        <source>Turn Volume Down</source>
        <translation>خفض مستوى الصوت</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease system volume</source>
        <translation>خفض مستوى صوت النظام</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Invalid step value</source>
        <translation>قيمة الخطوة غير صالحة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to adjust volume</source>
        <translation>تعذّر ضبط مستوى الصوت</translation>
    </message>
</context>
<context>
    <name>VolumeUpCommand</name>
    <message>
        <location line="-61"/>
        <source>Turn Volume Up</source>
        <translation>رفع مستوى الصوت</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase system volume</source>
        <translation>رفع مستوى صوت النظام</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Invalid step value</source>
        <translation>قيمة الخطوة غير صالحة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to adjust volume</source>
        <translation>تعذّر ضبط مستوى الصوت</translation>
    </message>
</context>
<context>
    <name>WallpaperManager</name>
    <message>
        <location filename="../src/services/wallpaper/wallpaper-manager.cpp" line="+68"/>
        <source>Setting the wallpaper is not supported in the current environment</source>
        <translation>تعيين خلفية الشاشة غير مدعوم في البيئة الحالية</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No such file: %1</source>
        <translation>لا يوجد ملف بهذا الاسم: %1</translation>
    </message>
</context>
<context>
    <name>WinControlPanelRootItem</name>
    <message>
        <location filename="../src/root-search/control-panel/control-panel-root-provider.cpp" line="+104"/>
        <location line="+10"/>
        <source>Control Panel</source>
        <translation>لوحة التحكم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Where</source>
        <translation>الموقع</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open Applet</source>
        <translation>فتح البريمج</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Path</source>
        <translation>نسخ المسار</translation>
    </message>
</context>
<context>
    <name>WinControlPanelRootProvider</name>
    <message>
        <location line="+51"/>
        <source>Control Panel</source>
        <translation>لوحة التحكم</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Control Panel applets and system tasks.</source>
        <translation>بريمجات لوحة التحكم ومهام النظام.</translation>
    </message>
</context>
<context>
    <name>WinControlPanelTaskRootItem</name>
    <message>
        <location line="-41"/>
        <location line="+11"/>
        <source>Control Panel</source>
        <translation>لوحة التحكم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Task ID</source>
        <translation>معرّف المهمة</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Open</source>
        <translation>فتح</translation>
    </message>
</context>
<context>
    <name>WinSettingsPage</name>
    <message>
        <location filename="../src/root-search/windows-settings/windows-settings-root-provider.cpp" line="-114"/>
        <source>Display</source>
        <translation>العرض</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>System</source>
        <translation>النظام</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Night Light</source>
        <translation>الإضاءة الليلية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sound</source>
        <translation>الصوت</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Volume Mixer</source>
        <translation>خالط مستوى الصوت</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notifications</source>
        <translation>الإشعارات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Focus</source>
        <translation>التركيز</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Power &amp; Battery</source>
        <translation>الطاقة والبطارية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Storage</source>
        <translation>التخزين</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Nearby Sharing</source>
        <translation>المشاركة القريبة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Multitasking</source>
        <translation>تعدد المهام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activation</source>
        <translation>التنشيط</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Troubleshoot</source>
        <translation>استكشاف الأخطاء وإصلاحها</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Recovery</source>
        <translation>الاسترداد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Projecting to This PC</source>
        <translation>العرض على هذا الكمبيوتر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remote Desktop</source>
        <translation>سطح المكتب البعيد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clipboard</source>
        <translation>الحافظة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>About</source>
        <translation>حول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional Features</source>
        <translation>الميزات الاختيارية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>For Developers</source>
        <translation>للمطورين</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Bluetooth &amp; Devices</source>
        <translation>Bluetooth والأجهزة</translation>
    </message>
    <message>
        <location line="-8"/>
        <source>Devices</source>
        <translation>الأجهزة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Printers &amp; Scanners</source>
        <translation>الطابعات والماسحات الضوئية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mobile Devices</source>
        <translation>الأجهزة المحمولة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cameras</source>
        <translation>الكاميرات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mouse</source>
        <translation>الماوس</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Touchpad</source>
        <translation>لوحة اللمس</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pen &amp; Windows Ink</source>
        <translation>القلم وWindows Ink</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AutoPlay</source>
        <translation>التشغيل التلقائي</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Network &amp; Internet</source>
        <translation>الشبكة والإنترنت</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Wi-Fi</source>
        <translation>Wi-Fi</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ethernet</source>
        <translation>Ethernet</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mobile Hotspot</source>
        <translation>نقطة الاتصال المحمولة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Airplane Mode</source>
        <translation>وضع الطيران</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Proxy</source>
        <translation>الوكيل (Proxy)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dial-up</source>
        <translation>الطلب الهاتفي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Advanced Network Settings</source>
        <translation>إعدادات الشبكة المتقدمة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Background</source>
        <translation>الخلفية</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Personalization</source>
        <translation>إضفاء الطابع الشخصي</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Colors</source>
        <translation>الألوان</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Themes</source>
        <translation>السمات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lock Screen</source>
        <translation>شاشة القفل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Touch Keyboard</source>
        <translation>لوحة المفاتيح التي تعمل باللمس</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start</source>
        <translation>ابدأ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Taskbar</source>
        <translation>شريط المهام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fonts</source>
        <translation>الخطوط</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dynamic Lighting</source>
        <translation>الإضاءة الديناميكية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Installed Apps</source>
        <translation>التطبيقات المثبّتة</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Apps</source>
        <translation>التطبيقات</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Default Apps</source>
        <translation>التطبيقات الافتراضية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Offline Maps</source>
        <translation>الخرائط غير المتصلة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Apps for Websites</source>
        <translation>تطبيقات لمواقع الويب</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Video Playback</source>
        <translation>تشغيل الفيديو</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Startup Apps</source>
        <translation>تطبيقات بدء التشغيل</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Your Info</source>
        <translation>معلوماتك</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Accounts</source>
        <translation>الحسابات</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Email &amp; Accounts</source>
        <translation>البريد الإلكتروني والحسابات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sign-in Options</source>
        <translation>خيارات تسجيل الدخول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Access Work or School</source>
        <translation>الوصول إلى العمل أو المؤسسة التعليمية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Family &amp; Other Users</source>
        <translation>العائلة والمستخدمون الآخرون</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows Backup</source>
        <translation>النسخ الاحتياطي في Windows</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Date &amp; Time</source>
        <translation>التاريخ والوقت</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Time &amp; Language</source>
        <translation>الوقت واللغة</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Language &amp; Region</source>
        <translation>اللغة والمنطقة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Typing</source>
        <translation>الكتابة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Speech</source>
        <translation>الكلام</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Game Bar</source>
        <translation>شريط الألعاب</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Gaming</source>
        <translation>الألعاب</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Captures</source>
        <translation>الالتقاطات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Game Mode</source>
        <translation>وضع اللعبة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Text Size</source>
        <translation>حجم النص</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Accessibility</source>
        <translation>إمكانية الوصول</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Visual Effects</source>
        <translation>التأثيرات المرئية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Magnifier</source>
        <translation>المكبّر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Color Filters</source>
        <translation>عوامل تصفية الألوان</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Contrast Themes</source>
        <translation>سمات التباين</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Narrator</source>
        <translation>الراوي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Accessibility Audio</source>
        <translation>صوت إمكانية الوصول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Captions</source>
        <translation>التسميات التوضيحية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Accessibility Keyboard</source>
        <translation>لوحة مفاتيح إمكانية الوصول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Accessibility Mouse</source>
        <translation>ماوس إمكانية الوصول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Eye Control</source>
        <translation>التحكم بالعين</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Windows Security</source>
        <translation>أمن Windows</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Privacy &amp; Security</source>
        <translation>الخصوصية والأمان</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Find My Device</source>
        <translation>العثور على جهازي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Privacy</source>
        <translation>الخصوصية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Location</source>
        <translation>الموقع</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Camera Access</source>
        <translation>الوصول إلى الكاميرا</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Microphone Access</source>
        <translation>الوصول إلى الميكروفون</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activity History</source>
        <translation>محفوظات النشاط</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Diagnostics &amp; Feedback</source>
        <translation>التشخيص والملاحظات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search Permissions</source>
        <translation>أذونات البحث</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Windows Update</source>
        <translation>Windows Update</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Update History</source>
        <translation>محفوظات التحديث</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Advanced Update Options</source>
        <translation>خيارات التحديث المتقدمة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows Insider Program</source>
        <translation>برنامج Windows Insider</translation>
    </message>
</context>
<context>
    <name>WinSettingsPageRootItem</name>
    <message>
        <location line="+37"/>
        <source>System Settings</source>
        <translation>إعدادات النظام</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Settings</source>
        <translation>الإعدادات</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Name</source>
        <translation>الاسم</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Category</source>
        <translation>الفئة</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open %1 Settings</source>
        <translation>فتح إعدادات %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy URL</source>
        <translation>نسخ عنوان URL</translation>
    </message>
</context>
<context>
    <name>WinSettingsRootProvider</name>
    <message>
        <location line="+13"/>
        <source>Windows Settings</source>
        <translation>إعدادات Windows</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pages of the Windows Settings app.</source>
        <translation>صفحات تطبيق إعدادات Windows.</translation>
    </message>
</context>
<context>
    <name>WindowManagementExtension</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+56"/>
        <source>Window Management</source>
        <translation>إدارة النوافذ</translation>
    </message>
</context>
<context>
    <name>WindowsAppDatabase</name>
    <message>
        <location filename="../src/services/app-service/windows/win-app-database.cpp" line="+1125"/>
        <source>File Explorer</source>
        <translation>مستكشف الملفات</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Terminal</source>
        <translation>الطرفية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Command Prompt</source>
        <translation>موجه الأوامر</translation>
    </message>
</context>
<context>
    <name>WindowsApplication</name>
    <message>
        <location filename="../src/services/app-service/windows/win-app.hpp" line="+74"/>
        <source>%1: Run as Administrator</source>
        <translation>%1: التشغيل كمسؤول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run as Administrator</source>
        <translation>التشغيل كمسؤول</translation>
    </message>
</context>
<context>
    <name>WindowsGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/windows-global-shortcut-backend.cpp" line="+308"/>
        <source>unsupported or invalid trigger</source>
        <translation>مفتاح تفعيل غير مدعوم أو غير صالح</translation>
    </message>
</context>
<context>
    <name>WindowsUpdateInstaller</name>
    <message>
        <location filename="../src/services/update/windows-update-installer.cpp" line="+184"/>
        <source>This installation cannot update itself</source>
        <translation>لا يمكن لهذا التثبيت تحديث نفسه</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>The update is not signed</source>
        <translation>التحديث غير موقَّع</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Update signature verification failed (0x%1)</source>
        <translation>فشل التحقق من توقيع التحديث (0x%1)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Update is signed by %1, expected %2</source>
        <translation>التحديث موقَّع من %1، والمتوقع %2</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Verifying update…</source>
        <translation>جارٍ التحقق من التحديث…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Update has no version information</source>
        <translation>لا يتضمن التحديث معلومات الإصدار</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Update version mismatch: expected %1, found %2</source>
        <translation>عدم تطابق إصدار التحديث: المتوقع %1، والموجود %2</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Starting installer…</source>
        <translation>جارٍ بدء المثبّت…</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to start the installer</source>
        <translation>تعذّر بدء المثبّت</translation>
    </message>
</context>
<context>
    <name>X11GlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/x11-global-shortcut-backend.cpp" line="+147"/>
        <source>This shortcut is already in use by another application</source>
        <translation>هذا الاختصار مستخدم بالفعل من قِبل تطبيق آخر</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Modifier-only shortcuts are not supported</source>
        <translation>الاختصارات المكوّنة من مفاتيح التعديل فقط غير مدعومة</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unsupported trigger key</source>
        <translation>مفتاح التشغيل غير مدعوم</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Trigger key is not present on this keyboard</source>
        <translation>مفتاح التشغيل غير موجود في لوحة المفاتيح هذه</translation>
    </message>
</context>
<context>
    <name>X11Workspace</name>
    <message>
        <location filename="../src/services/window-manager/x11/x11-window-manager.cpp" line="+424"/>
        <source>Desktop %1</source>
        <translation>سطح المكتب %1</translation>
    </message>
</context>
<context>
    <name>XdpFileChooser</name>
    <message>
        <location filename="../src/services/file-chooser/xdp-file-chooser/xdp-file-chooser.cpp" line="+48"/>
        <source>Save</source>
        <translation>حفظ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save as</source>
        <translation>حفظ باسم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select</source>
        <translation>تحديد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select a directory</source>
        <translation>تحديد مجلد</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select files</source>
        <translation>تحديد ملفات</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Select a file</source>
        <translation>تحديد ملف</translation>
    </message>
</context>
<context>
    <name>XxHotkeyGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/xx-hotkey-global-shortcut-backend.cpp" line="+108"/>
        <source>Unsupported trigger key</source>
        <translation>مفتاح التشغيل غير مدعوم</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Compositor does not support global hotkeys</source>
        <translation>لا يدعم المركّب اختصارات لوحة المفاتيح العامة</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Hotkey binding was lost</source>
        <translation>فُقد ربط الاختصار</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Compositor denied the bind. Try another key combination.</source>
        <translation>رفض المركّب الربط. جرّب تركيبة مفاتيح أخرى.</translation>
    </message>
</context>
<context>
    <name>browser-extension</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="-58"/>
        <source>No browser connected</source>
        <translation>لا يوجد متصفح متصل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You need to connect at least one browser to vicinae using the browser extension in order to use this command.</source>
        <translation>لاستخدام هذا الأمر، يجب ربط متصفح واحد على الأقل بـ Vicinae عبر إضافة المتصفح.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open documentation</source>
        <translation>فتح التوثيق</translation>
    </message>
</context>
<context>
    <name>clipboard-history-view-host</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-view-host.cpp" line="-232"/>
        <source>Text</source>
        <translation>نص</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Link</source>
        <translation>رابط</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Image</source>
        <translation>صورة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>File</source>
        <translation>ملف</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown</source>
        <translation>غير معروف</translation>
    </message>
</context>
<context>
    <name>emoji-categories</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="-52"/>
        <source>Smileys &amp; Emotion</source>
        <translation>الوجوه الضاحكة والمشاعر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>People &amp; Body</source>
        <translation>الأشخاص والجسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Animals &amp; Nature</source>
        <translation>الحيوانات والطبيعة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Food &amp; Drink</source>
        <translation>الطعام والشراب</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Travel &amp; Places</source>
        <translation>السفر والأماكن</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activities</source>
        <translation>الأنشطة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Objects</source>
        <translation>الأشياء</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>الرموز</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Flags</source>
        <translation>الأعلام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Math</source>
        <translation>الرياضيات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arrows</source>
        <translation>الأسهم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Currency</source>
        <translation>العملات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Punctuation</source>
        <translation>علامات الترقيم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shapes</source>
        <translation>الأشكال</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Misc Symbols</source>
        <translation>رموز متنوعة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Greek</source>
        <translation>اليونانية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Number Forms</source>
        <translation>صيغ الأرقام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fancy Letters</source>
        <translation>حروف مزخرفة</translation>
    </message>
</context>
<context>
    <name>emoji-grid-model</name>
    <message>
        <location line="+131"/>
        <source>Copy</source>
        <translation>نسخ</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy name</source>
        <translation>نسخ الاسم</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy unicode codepoint</source>
        <translation>نسخ رمز Unicode</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy category</source>
        <translation>نسخ الفئة</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Skin tones</source>
        <translation>ألوان البشرة</translation>
    </message>
</context>
<context>
    <name>file-list-item</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="+100"/>
        <source>Copy file</source>
        <translation>نسخ الملف</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy file path</source>
        <translation>نسخ مسار الملف</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy file name</source>
        <translation>نسخ اسم الملف</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Copy mime type</source>
        <translation>نسخ نوع MIME</translation>
    </message>
</context>
<context>
    <name>font-categories</name>
    <message>
        <location filename="../src/services/font-service/font-service.cpp" line="+142"/>
        <source>Latin</source>
        <translation>اللاتينية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cyrillic</source>
        <translation>السيريلية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Greek</source>
        <translation>اليونانية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Monospace</source>
        <translation>أحادية المسافة</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Emoji</source>
        <translation>الرموز التعبيرية</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Japanese</source>
        <translation>اليابانية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Korean</source>
        <translation>الكورية</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Simplified Chinese</source>
        <translation>الصينية المبسطة</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Traditional Chinese</source>
        <translation>الصينية التقليدية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arabic</source>
        <translation>العربية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hebrew</source>
        <translation>العبرية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Thai</source>
        <translation>التايلاندية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lao</source>
        <translation>اللاوية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Devanagari</source>
        <translation>الديفناغارية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bengali</source>
        <translation>البنغالية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Gurmukhi</source>
        <translation>الغورموخية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Gujarati</source>
        <translation>الغوجاراتية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tamil</source>
        <translation>التاميلية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Telugu</source>
        <translation>التيلوغوية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Kannada</source>
        <translation>الكانادية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Malayalam</source>
        <translation>المالايالامية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sinhala</source>
        <translation>السنهالية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Armenian</source>
        <translation>الأرمنية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Georgian</source>
        <translation>الجورجية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Thaana</source>
        <translation>الثانا</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tibetan</source>
        <translation>التبتية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Myanmar</source>
        <translation>البورمية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Khmer</source>
        <translation>الخميرية</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Syriac</source>
        <translation>السريانية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ogham</source>
        <translation>الأوغامية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Runic</source>
        <translation>الرونية</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>N&apos;Ko</source>
        <translation>نكو</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>الرموز</translation>
    </message>
</context>
<context>
    <name>font-grid-model</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="+26"/>
        <source>Copy font family</source>
        <translation>نسخ عائلة الخط</translation>
    </message>
</context>
<context>
    <name>keybind-manager</name>
    <message>
        <location filename="../src/internal/keyboard/keybind-manager.cpp" line="+9"/>
        <source>Toggle action panel</source>
        <translation>تبديل لوحة الإجراءات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle the action panel to access and filter through the list of available actions for the currently selected item</source>
        <translation>فتح لوحة الإجراءات أو إغلاقها للوصول إلى قائمة الإجراءات المتاحة للعنصر المحدد حاليًا وتصفيتها</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open Search Filter</source>
        <translation>فتح عامل تصفية البحث</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the search filter selector if present</source>
        <translation>فتح أداة اختيار عامل تصفية البحث إن وُجدت</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open settings window</source>
        <translation>فتح نافذة الإعدادات</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open this settings window from the launcher window</source>
        <translation>فتح نافذة الإعدادات هذه من نافذة المشغّل</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Open Action</source>
        <translation>إجراء الفتح العام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can open the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تفتح العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Copy Action</source>
        <translation>إجراء النسخ العام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can copy the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تنسخ العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Name Action</source>
        <translation>إجراء نسخ الاسم</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can copy the name of the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تنسخ اسم العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Path Action</source>
        <translation>إجراء نسخ المسار</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can copy the path of the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تنسخ مسار العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Save Action</source>
        <translation>إجراء الحفظ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can save the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تحفظ العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Duplicate Action</source>
        <translation>إجراء التكرار</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can duplicate the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تكرّر العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic New Action</source>
        <translation>إجراء الإنشاء العام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that create something</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تنشئ شيئًا ما</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Move Up Action</source>
        <translation>إجراء النقل للأعلى</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can move up the selected item. This does not affect list navigation controls.</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تنقل العنصر المحدد للأعلى. لا يؤثر هذا في عناصر التحكم بالتنقل في القائمة.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Move Down Action</source>
        <translation>إجراء النقل للأسفل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can move down the selected item. This does not affect list navigation controls.</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تنقل العنصر المحدد للأسفل. لا يؤثر هذا في عناصر التحكم بالتنقل في القائمة.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Refresh Action</source>
        <translation>إجراء التحديث العام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can refresh the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تحدّث العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Pin Action</source>
        <translation>إجراء التثبيت العام</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can pin the selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تثبّت العنصر المحدد</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove Action</source>
        <translation>إجراء الإزالة</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can remove the selected item. This is normally used for small, not too impactful removals.</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تزيل العنصر المحدد. يُستخدم عادةً لعمليات الإزالة الصغيرة قليلة التأثير.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Dangerous Remove Action</source>
        <translation>إجراء الإزالة الخطِر</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that perform an impactful removal, generally accompanied by a confirmation dialog.</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تُجري إزالة مؤثرة، وتكون مصحوبة عادةً بمربع حوار للتأكيد.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit Action</source>
        <translation>إجراء التعديل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can edit the currently selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تعدّل العنصر المحدد حاليًا</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit Secondary Action</source>
        <translation>إجراء التعديل الثانوي</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can edit a secondary characteristic of the currently selected item</source>
        <translation>يمكن أن تستخدمه الإجراءات التي تعدّل خاصية ثانوية للعنصر المحدد حاليًا</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run as Administrator</source>
        <translation>التشغيل كمسؤول</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Runs the application with elevated privileges</source>
        <translation>تشغيل التطبيق بامتيازات مرتفعة</translation>
    </message>
</context>
<context>
    <name>macos-update-installer</name>
    <message>
        <location filename="../src/services/update/macos-update-installer.mm" line="-183"/>
        <source>Update image contains more than one app</source>
        <translation>تحتوي صورة التحديث على أكثر من تطبيق واحد</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to list update image: %1</source>
        <translation>تعذّر سرد محتويات صورة التحديث: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No app found in update image</source>
        <translation>لم يُعثر على أي تطبيق في صورة التحديث</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to read the update&apos;s code signature</source>
        <translation>تعذّرت قراءة توقيع الشيفرة الخاص بالتحديث</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Failed to build the signature requirement</source>
        <translation>تعذّر إنشاء متطلبات التوقيع</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Update signature verification failed (%1)</source>
        <translation>فشل التحقق من توقيع التحديث (%1)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Update has no CFBundleShortVersionString</source>
        <translation>لا يتضمن التحديث CFBundleShortVersionString</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Update version mismatch: expected %1, found %2</source>
        <translation>عدم تطابق إصدار التحديث: المتوقع %1، والموجود %2</translation>
    </message>
</context>
<context>
    <name>media-extension</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="-198"/>
        <source>%1 — %2</source>
        <translation>%1 — %2</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>No media player is running</source>
        <translation>لا يوجد مشغّل وسائط قيد التشغيل</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No media player matches &quot;%1&quot;</source>
        <translation>لا يوجد مشغّل وسائط يطابق &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+129"/>
        <source>Volume %1%</source>
        <translation>مستوى الصوت %1%</translation>
    </message>
</context>
<context>
    <name>shortcut-conflict</name>
    <message>
        <location filename="../src/ui/settings/shortcut-conflict.cpp" line="+10"/>
        <source>Modifier required</source>
        <translation>مفتاح التعديل مطلوب</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+5"/>
        <source>Already bound to &quot;%1&quot;</source>
        <translation>مرتبط مسبقًا بـ &quot;%1&quot;</translation>
    </message>
</context>
<context>
    <name>utils</name>
    <message>
        <location filename="../src/utils/utils.cpp" line="+88"/>
        <source>0 bytes</source>
        <translation>0 بايت</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>bytes</source>
        <translation>بايت</translation>
    </message>
</context>
<context>
    <name>virtual-desktops</name>
    <message>
        <location filename="../src/services/window-manager/windows/virtual-desktops.cpp" line="+67"/>
        <source>Desktop %1</source>
        <translation>سطح المكتب %1</translation>
    </message>
</context>
</TS>
