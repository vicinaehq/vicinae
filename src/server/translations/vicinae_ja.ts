<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ja_JP">
<context>
    <name>AI::AcpProvider</name>
    <message>
        <location filename="../src/services/ai/acp/acp-provider.cpp" line="+605"/>
        <source>Not installed</source>
        <translation>未インストール</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Requires Node.js</source>
        <translation>Node.js が必要です</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Not signed in. Run &quot;%1&quot; in a terminal to sign in.</source>
        <translation>サインインしていません。ターミナルで &quot;%1&quot; を実行してサインインしてください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Not signed in. Sign in to the agent from a terminal.</source>
        <translation>サインインしていません。ターミナルからエージェントにサインインしてください。</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Starting %1…</source>
        <translation>%1 を起動中…</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+98"/>
        <source>Could not start %1.</source>
        <translation>%1 を起動できませんでした。</translation>
    </message>
    <message>
        <location line="-74"/>
        <location line="+9"/>
        <source>No command is set.</source>
        <translation>コマンドが設定されていません。</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Could not find %1.</source>
        <translation>%1 が見つかりませんでした。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Requires Node.js to run %1, or %2 to be installed.</source>
        <translation>%1 を実行するには Node.js、または %2 のインストールが必要です。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is not installed, or could not be found.</source>
        <translation>%1 がインストールされていないか、見つかりませんでした。</translation>
    </message>
    <message>
        <location line="+76"/>
        <source>Timed out waiting for %1 to respond.</source>
        <translation>%1 の応答待ちがタイムアウトしました。</translation>
    </message>
    <message>
        <location line="+247"/>
        <source>The agent was restarted, send your message again.</source>
        <translation>エージェントが再起動されました。メッセージをもう一度送信してください。</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>The selected reasoning level is no longer available. Choose another level and try again.</source>
        <translation>選択した推論レベルは現在利用できません。別のレベルを選択してやり直してください。</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>The agent declined to respond.</source>
        <translation>エージェントが応答を拒否しました。</translation>
    </message>
</context>
<context>
    <name>AI::Agent</name>
    <message>
        <location filename="../src/services/ai/agentic-loop.cpp" line="+211"/>
        <source>The agent reached its step limit.</source>
        <translation>エージェントがステップ数の上限に達しました。</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>This model is not available right now.</source>
        <translation>このモデルは現在利用できません。</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Could not start the response.</source>
        <translation>応答を開始できませんでした。</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>The model returned an invalid tool call.</source>
        <translation>モデルが無効なツール呼び出しを返しました。</translation>
    </message>
    <message>
        <location line="+139"/>
        <location line="+187"/>
        <source>Tool execution was cancelled.</source>
        <translation>ツールの実行がキャンセルされました。</translation>
    </message>
    <message>
        <location line="-165"/>
        <location line="+60"/>
        <source>This tool is not enabled.</source>
        <translation>このツールは有効になっていません。</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+17"/>
        <source>The user declined to run this tool.</source>
        <translation>ユーザーがこのツールの実行を拒否しました。</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>The tool did not return a result.</source>
        <translation>ツールから結果が返されませんでした。</translation>
    </message>
</context>
<context>
    <name>AI::LocalProvider</name>
    <message>
        <location filename="../src/services/ai/local/local-provider.cpp" line="+22"/>
        <source>Vicinae-managed models, mostly for dictation purposes.</source>
        <translation>Vicinae が管理するモデル（主に音声入力用）。</translation>
    </message>
    <message>
        <location filename="../src/services/ai/local/local-provider.hpp" line="+26"/>
        <source>Built-in</source>
        <translation>内蔵</translation>
    </message>
</context>
<context>
    <name>AIChatCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="+30"/>
        <source>AI Chat</source>
        <translation>AI チャット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open your AI conversations in a dedicated window.</source>
        <translation>AI との会話を専用ウィンドウで開きます。</translation>
    </message>
</context>
<context>
    <name>AIModelDeleteDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/AIModelDeleteDialog.qml" line="+28"/>
        <source>Delete %1?</source>
        <translation>「%1」を削除しますか？</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The model file will be removed from disk. You can download it again at any time.</source>
        <translation>モデルファイルはディスクから削除されます。いつでも再ダウンロードできます。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
</context>
<context>
    <name>AIModelRow</name>
    <message>
        <location filename="../src/ui/qml/settings/AIModelRow.qml" line="+106"/>
        <source>Download</source>
        <translation>ダウンロード</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Downloading</source>
        <translation>ダウンロード中</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1%</source>
        <translation>%1%</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Delete model file</source>
        <translation>モデルファイルを削除</translation>
    </message>
</context>
<context>
    <name>AIProviderErrorDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderErrorDialog.qml" line="+69"/>
        <source>Copied!</source>
        <translation>コピーしました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
</context>
<context>
    <name>AIProviderPicker</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderPicker.qml" line="+123"/>
        <source>Search providers…</source>
        <translation>プロバイダーを検索…</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>No providers match.</source>
        <translation>一致するプロバイダーがありません。</translation>
    </message>
    <message>
        <location line="+104"/>
        <source>Add another</source>
        <translation>さらに追加</translation>
    </message>
</context>
<context>
    <name>AIProviderSetupDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderSetupDialog.qml" line="+86"/>
        <source>Set up %1</source>
        <translation>%1 をセットアップ</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Instance ID</source>
        <translation>インスタンス ID</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>A unique identifier for this instance.</source>
        <translation>このインスタンスの一意の識別子。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>This instance ID is already in use.</source>
        <translation>このインスタンス ID はすでに使用されています。</translation>
    </message>
    <message>
        <location line="+104"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add</source>
        <translation>追加</translation>
    </message>
</context>
<context>
    <name>AIProviderView</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProviderView.qml" line="+108"/>
        <source>Providers</source>
        <translation>プロバイダー</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Remove</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+76"/>
        <source>Configuration</source>
        <translation>設定</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Details</source>
        <translation>詳細</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Models</source>
        <translation>モデル</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>No models available. Check the connection and configuration.</source>
        <translation>利用可能なモデルがありません。接続と設定を確認してください。</translation>
    </message>
</context>
<context>
    <name>AIProvidersOverview</name>
    <message>
        <location filename="../src/ui/qml/settings/AIProvidersOverview.qml" line="+183"/>
        <source>Your providers</source>
        <translation>登録済みプロバイダー</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Add provider</source>
        <translation>プロバイダーを追加</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Models from every provider you set up are available to all AI features, including dictation.</source>
        <translation>設定したすべてのプロバイダーのモデルは、音声入力を含むすべての AI 機能で利用できます。</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>API keys are stored unencrypted. To protect them, turn on Encrypt sensitive data in the Advanced settings.</source>
        <translation>API キーは暗号化されずに保存されています。保護するには、「詳細設定」で「機密データを暗号化」をオンにしてください。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No providers yet. Add one to start using AI features.</source>
        <translation>プロバイダーがまだありません。AI 機能を使うにはプロバイダーを追加してください。</translation>
    </message>
</context>
<context>
    <name>AISettingsModel</name>
    <message>
        <location filename="../src/ui/settings/ai-settings-model.cpp" line="+73"/>
        <source>Built-in</source>
        <translation>内蔵</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cloud APIs</source>
        <translation>クラウド API</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Self-hosted</source>
        <translation>セルフホスト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Agents</source>
        <translation>エージェント</translation>
    </message>
    <message>
        <location line="+283"/>
        <source>No models installed</source>
        <translation>インストール済みモデルなし</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n model(s) installed</source>
        <translation>
            <numerusform>%n 個のモデルがインストール済み</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No models found</source>
        <translation>モデルが見つかりません</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n model(s)</source>
        <translation>
            <numerusform>%n 個のモデル</numerusform>
        </translation>
    </message>
    <message>
        <location line="+123"/>
        <location line="+90"/>
        <source>Not connected</source>
        <translation>未接続</translation>
    </message>
</context>
<context>
    <name>AboutSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/AboutSettingsPage.qml" line="+61"/>
        <source>Version %1 - Commit %2
(%3)</source>
        <translation>バージョン %1 - コミット %2
(%3)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Documentation</source>
        <translation>ドキュメント</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Report a Bug</source>
        <translation>バグを報告</translation>
    </message>
</context>
<context>
    <name>ActionListPanel</name>
    <message>
        <location filename="../src/ui/qml/actions/ActionListPanel.qml" line="+14"/>
        <source>No matching actions</source>
        <translation>一致するアクションがありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter actions...</source>
        <translation>アクションを絞り込む…</translation>
    </message>
</context>
<context>
    <name>AddVocabCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+27"/>
        <source>Add Word to Vocabulary</source>
        <translation>単語を辞書に追加</translation>
    </message>
</context>
<context>
    <name>AdvancedSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/AdvancedSettingsPage.qml" line="+35"/>
        <source>Input &amp; Navigation</source>
        <translation>入力とナビゲーション</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pop on backspace</source>
        <translation>Backspace で戻る</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pop back in navigation on backspace when no input is present.</source>
        <translation>入力が空のときに Backspace キーで前の画面に戻ります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Activate on single click</source>
        <translation>シングルクリックで実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activate items with a single click instead of requiring a double click.</source>
        <translation>ダブルクリックではなくシングルクリックで項目を実行します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Wrap navigation</source>
        <translation>ナビゲーションをループ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Wrap around to the opposite end when moving past the first or last item.</source>
        <translation>先頭または末尾の項目を越えて移動したとき、反対側の端に戻ります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>IME handling</source>
        <translation>IME の処理</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include IME Preedit strings as part of search queries.</source>
        <translation>IME の変換前文字列（プリエディット）を検索クエリに含めます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keybinding Scheme</source>
        <translation>キーバインドスキーム</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Default uses the standard macOS keys (arrows, Ctrl+N/P); Vim uses Ctrl+J/K and Ctrl+H/L; Emacs uses Ctrl+N/P and Ctrl+Opt+B/F for navigation, plus Emacs editing in the search bar.</source>
        <translation>Default は標準の macOS キー（矢印キー、Ctrl+N/P）、Vim は Ctrl+J/K と Ctrl+H/L、Emacs はナビゲーションに Ctrl+N/P と Ctrl+Opt+B/F を使用し、検索バーでは Emacs 風の編集操作が有効になります。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Default and Vim use Ctrl+J/K and Ctrl+H/L; Emacs uses Ctrl+N/P and Ctrl+Alt+B/F for navigation, plus Emacs editing in the search bar.</source>
        <translation>Default と Vim は Ctrl+J/K と Ctrl+H/L を使用し、Emacs はナビゲーションに Ctrl+N/P と Ctrl+Alt+B/F を使用し、検索バーでは Emacs 風の編集操作が有効になります。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Search</source>
        <translation>検索</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Root file search</source>
        <translation>ルート検索でファイルを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Files are searched asynchronously, so if enabled you should expect a slight delay for file search results to show up.</source>
        <translation>ファイルは非同期で検索されるため、有効にすると検索結果の表示にわずかな遅延が生じる場合があります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Favicon Fetching</source>
        <translation>ファビコンの取得</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The favicon provider used to load favicons where needed. Select &apos;None&apos; to turn off favicon loading.</source>
        <translation>必要な箇所でファビコンを読み込むためのプロバイダーです。読み込みをオフにするには「なし」を選択してください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>System</source>
        <translation>システム</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Input server</source>
        <translation>入力サーバー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Whether to spawn the input server at startup. This needs to be enabled in order to support snippets, paste to active window, and other features that require input monitoring or injection.</source>
        <translation>起動時に入力サーバーを起動するかどうかを指定します。スニペット、アクティブウィンドウへの貼り付け、その他入力の監視や送信を必要とする機能を利用するには有効にする必要があります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Tray icon</source>
        <translation>トレイアイコン</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show the Vicinae icon in the system tray. You may need to restart Vicinae.</source>
        <translation>システムトレイに Vicinae アイコンを表示します。Vicinae の再起動が必要になる場合があります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Update notice</source>
        <translation>アップデート通知</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show a notice in the launcher when an update is available.</source>
        <translation>アップデートが利用可能なときにランチャー内に通知を表示します。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Security</source>
        <translation>セキュリティ</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Encrypt sensitive data</source>
        <translation>機密データを暗号化</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Encrypt sensitive data at rest, such as clipboard history and internal databases (OAuth tokens, extension local storage, API keys). Note that some components, such as on-disk clipboard history, may not be retroactively affected when toggling this option. Turning on this option may ask you to unlock your keychain. Requires a restart in order to apply.</source>
        <translation>クリップボード履歴や内部データベース（OAuth トークン、拡張機能のローカルストレージ、API キー）などの保存時機密データを暗号化します。この設定を切り替えても、ディスク上のクリップボード履歴など一部のデータには遡って適用されない場合があります。オンにするとキーチェーンのロック解除を求められることがあります。適用には再起動が必要です。</translation>
    </message>
</context>
<context>
    <name>AgentFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+198"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this agent is shown in model lists.</source>
        <translation>モデル一覧でこのエージェントを表示する際の名前。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Command</source>
        <translation>コマンド</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Command that starts the agent in ACP mode, with its arguments.</source>
        <translation>ACP モードでエージェントを起動するコマンドとその引数。</translation>
    </message>
</context>
<context>
    <name>AiCommandFormView</name>
    <message>
        <location filename="../src/ui/qml/views/AiCommandFormView.qml" line="+29"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Fix Spelling and Grammar</source>
        <translation>スペルと文法を修正</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Prompt</source>
        <translation>プロンプト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type { to insert the selected text, the clipboard or an argument. When pasted, the response replaces the selection if there is one.</source>
        <translation>{ を入力すると、選択中のテキスト、クリップボード、または引数を挿入できます。貼り付け時、テキストが選択されている場合は応答で置き換えられます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Fix the spelling and grammar of {selection}. Keep my wording and tone.</source>
        <translation>{selection} のスペルと文法を修正してください。表現やトーンは維持してください。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Model</source>
        <translation>モデル</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Output</source>
        <translation>出力</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Icon</source>
        <translation>アイコン</translation>
    </message>
</context>
<context>
    <name>AiCommandFormViewHost</name>
    <message>
        <location filename="../src/builtins/ai/ai-command-form-view-host.cpp" line="+44"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>「%1」を編集</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Duplicate &quot;%1&quot;</source>
        <translation>「%1」を複製</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Create AI Command</source>
        <translation>AI コマンドを作成</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Save Command</source>
        <translation>コマンドを保存</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Create Command</source>
        <translation>コマンドを作成</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Copy of %1</source>
        <translation>%1 のコピー</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Selected Text</source>
        <translation>選択中のテキスト</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clipboard Text or Image</source>
        <translation>クリップボードのテキストまたは画像</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Argument</source>
        <translation>引数</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Default</source>
        <translation>デフォルト</translation>
    </message>
    <message>
        <location line="+81"/>
        <source>Enter a name</source>
        <translation>名前を入力</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Another command has this name</source>
        <translation>同じ名前のコマンドがすでに存在します</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter a prompt</source>
        <translation>プロンプトを入力</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose a model</source>
        <translation>モデルを選択</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Failed to save command</source>
        <translation>コマンドの保存に失敗しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command saved</source>
        <translation>コマンドを保存しました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Command created</source>
        <translation>コマンドを作成しました</translation>
    </message>
</context>
<context>
    <name>AiCommandRootProvider</name>
    <message>
        <location filename="../src/root-search/ai-commands/ai-command-root-provider.cpp" line="+57"/>
        <source>AI Commands</source>
        <translation>AI コマンド</translation>
    </message>
</context>
<context>
    <name>AiCommandRun</name>
    <message>
        <location filename="../src/builtins/ai/ai-command-run.cpp" line="+116"/>
        <source>Cancel AI command</source>
        <translation>AI コマンドをキャンセル</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>No text selected</source>
        <translation>テキストが選択されていません</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Could not paste, copied to clipboard</source>
        <translation>貼り付けできなかったためクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copied to clipboard</source>
        <translation>クリップボードにコピーしました</translation>
    </message>
</context>
<context>
    <name>AiCommands</name>
    <message>
        <location filename="../src/builtins/ai/ai-commands.cpp" line="+19"/>
        <source>Paste in Active App</source>
        <translation>アクティブなアプリに貼り付け</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to Clipboard</source>
        <translation>クリップボードにコピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open in AI Chat</source>
        <translation>AI チャットで開く</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Set up an AI provider</source>
        <translation>AI プロバイダーをセットアップ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI commands need a language model to rewrite your text. Add an AI provider in the settings.</source>
        <translation>AI コマンドでテキストを書き換えるには言語モデルが必要です。設定から AI プロバイダーを追加してください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open AI Settings</source>
        <translation>AI 設定を開く</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Run Command</source>
        <translation>コマンドを実行</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit Command</source>
        <translation>コマンドを編集</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Duplicate Command</source>
        <translation>コマンドを複製</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Create AI Command</source>
        <translation>AI コマンドを作成</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Delete Command</source>
        <translation>コマンドを削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Delete &quot;%1&quot;?</source>
        <translation>「%1」を削除しますか？</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This AI command and its hotkey will be removed.</source>
        <translation>この AI コマンドと設定されたホットキーが削除されます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to delete command</source>
        <translation>コマンドの削除に失敗しました</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/ai-command-run.cpp" line="-136"/>
        <source>The clipboard is empty</source>
        <translation>クリップボードが空です</translation>
    </message>
    <message>
        <location line="+200"/>
        <source>No text selected</source>
        <translation>テキストが選択されていません</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Fill in the arguments from the root search</source>
        <translation>ルート検索から引数を入力してください</translation>
    </message>
</context>
<context>
    <name>AiCommandsViewHost</name>
    <message>
        <location filename="../src/builtins/ai/ai-commands-view-host.hpp" line="+20"/>
        <source>AI Commands ({count})</source>
        <translation>AI コマンド ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/ai-commands-view-host.cpp" line="+12"/>
        <source>Search AI commands...</source>
        <translation>AI コマンドを検索…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No AI commands yet</source>
        <translation>AI コマンドはまだありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a command to rewrite the selected text with AI from any app.</source>
        <translation>任意のアプリから選択したテキストを AI で書き換えるコマンドを作成できます。</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Model unavailable</source>
        <translation>モデル利用不可</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Model</source>
        <translation>モデル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unavailable</source>
        <translation>利用不可</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Output</source>
        <translation>出力</translation>
    </message>
</context>
<context>
    <name>AiExtension</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="+61"/>
        <source>AI</source>
        <translation>AI</translation>
    </message>
</context>
<context>
    <name>AiPreferences</name>
    <message>
        <location filename="../src/services/ai/ai-preferences.cpp" line="+39"/>
        <source>None</source>
        <translation>なし</translation>
    </message>
</context>
<context>
    <name>AlertWidget</name>
    <message>
        <location filename="../src/ui/alert/alert.hpp" line="+15"/>
        <source>Are you sure?</source>
        <translation>実行してもよろしいですか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This action cannot be undone</source>
        <translation>この操作は取り消せません</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Confirm</source>
        <translation>確認</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
</context>
<context>
    <name>AliasFormView</name>
    <message>
        <location filename="../src/ui/qml/views/AliasFormView.qml" line="+16"/>
        <source>Alias</source>
        <translation>エイリアス</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Additional words to index this item against</source>
        <translation>この項目の検索インデックスに追加するキーワード</translation>
    </message>
</context>
<context>
    <name>AliasFormViewHost</name>
    <message>
        <location filename="../src/builtins/root/alias-form-view-host.cpp" line="+27"/>
        <source>Set alias - %1</source>
        <translation>エイリアスを設定 - %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Submit</source>
        <translation>確定</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Alias modified</source>
        <translation>エイリアスを更新しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to modify alias</source>
        <translation>エイリアスの更新に失敗しました</translation>
    </message>
</context>
<context>
    <name>AppPreferences</name>
    <message>
        <location filename="../src/services/app-service/app-preferences.hpp" line="+36"/>
        <source>Default action</source>
        <translation>デフォルトアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Action to perform when the return key is pressed. Always default to &apos;launch&apos; if the app has no open window.</source>
        <translation>Return キーを押したときに実行するアクション。アプリが開いたウィンドウを持たない場合は常に「起動」になります。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Focus window</source>
        <translation>ウィンドウにフォーカス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Launch app</source>
        <translation>アプリを起動</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Launch Prefix</source>
        <translation>起動プレフィックス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom app launcher to use. Affects applications as well as their sub-actions.</source>
        <translation>使用するカスタムアプリランチャー。アプリケーションとそのサブアクションに影響します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+9"/>
        <location line="+6"/>
        <source>Application directories</source>
        <translation>アプリケーションディレクトリ</translation>
    </message>
    <message>
        <location line="-14"/>
        <source>Directories applications are sourced from. The list cannot be modified directly. In order to do so, you need to append additonal paths to the &lt;b&gt;XDG_DATA_DIRS&lt;/b&gt; environment variables.</source>
        <translation>アプリケーションを読み込むディレクトリです。このリストは直接変更できません。追加するには、環境変数 &lt;b&gt;XDG_DATA_DIRS&lt;/b&gt; にパスを追記してください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Directories applications are sourced from.</source>
        <translation>アプリケーションを読み込むディレクトリです。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Directories applications are sourced from. System directories are always scanned and cannot be removed.</source>
        <translation>アプリケーションを読み込むディレクトリです。システムディレクトリは常にスキャンされ、削除できません。</translation>
    </message>
</context>
<context>
    <name>AppRootItem</name>
    <message>
        <location filename="../src/root-search/apps/app-root-provider.cpp" line="+18"/>
        <location line="+24"/>
        <source>Application</source>
        <translation>アプリケーション</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where</source>
        <translation>場所</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens in terminal</source>
        <translation>ターミナルで開く</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Yes</source>
        <translation>はい</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No</source>
        <translation>いいえ</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Open Application</source>
        <translation>アプリケーションを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy App ID</source>
        <translation>アプリ ID をコピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy App Location</source>
        <translation>アプリの場所をコピー</translation>
    </message>
</context>
<context>
    <name>AppRootProvider</name>
    <message>
        <location line="+94"/>
        <source>Applications</source>
        <translation>アプリケーション</translation>
    </message>
</context>
<context>
    <name>AppSelectorModel</name>
    <message>
        <location filename="../src/ui/views/app-selector-model.cpp" line="+18"/>
        <location line="+49"/>
        <source>%1 (Default)</source>
        <translation>%1 (デフォルト)</translation>
    </message>
</context>
<context>
    <name>AppearanceSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/AppearanceSettingsPage.qml" line="+35"/>
        <location line="+7"/>
        <source>Theme</source>
        <translation>テーマ</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Font</source>
        <translation>フォント</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Font size</source>
        <translation>フォントサイズ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The base point size used to compute font sizes. Fractional values are accepted. Recommended range is [10.0;12.0].</source>
        <translation>フォントサイズの計算に使用する基準ポイントサイズです。小数も指定できます。推奨範囲は [10.0;12.0] です。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>e.g. 11</source>
        <translation>例: 11</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Icon Theme</source>
        <translation>アイコンテーマ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The icon theme used for system icons (applications, mime types, folder icons...). Does not affect builtin Vicinae icons.</source>
        <translation>システムアイコン（アプリケーション、MIME タイプ、フォルダアイコンなど）に使用するアイコンテーマです。Vicinae 内蔵アイコンには影響しません。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Window</source>
        <translation>ウィンドウ</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Window material</source>
        <translation>ウィンドウのマテリアル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Background material applied to the launcher window. Lower the window opacity to see it.</source>
        <translation>ランチャーウィンドウに適用する背景マテリアルです。効果を確認するにはウィンドウの不透明度を下げてください。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Window opacity</source>
        <translation>ウィンドウの不透明度</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. 1.0</source>
        <translation>例: 1.0</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Compact mode</source>
        <translation>コンパクトモード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show only the search bar at root; expand when a query is entered.</source>
        <translation>ルート画面では検索バーのみを表示し、クエリが入力されたときに展開します。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Floating status bar</source>
        <translation>フローティングステータスバー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let the status bar float over the content, which stays slightly visible under it. Disable to keep the content strictly above the status bar.</source>
        <translation>ステータスバーをコンテンツの上に浮かせて表示し、背後のコンテンツをうっすら透かして見せます。無効にすると、コンテンツはステータスバーより上の領域のみに表示されます。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Use layer shell</source>
        <translation>レイヤーシェルを使用</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Anchor the launcher as a Wayland layer surface (wlr-layer-shell) instead of a regular window. May require reopening Vicinae to fully apply.</source>
        <translation>ランチャーを通常のウィンドウではなく Wayland のレイヤーサーフェス（wlr-layer-shell）として固定します。完全に適用するには Vicinae の再起動が必要になる場合があります。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Client-side decorations</source>
        <translation>クライアントサイド装飾</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let Vicinae draw its own rounded borders and shadow instead of relying on the windowing system.</source>
        <translation>ウィンドウシステムに任せず、Vicinae 自身で角丸の枠線と影を描画します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Corner rounding</source>
        <translation>角丸の半径</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Radius of the launcher window corners, in pixels.</source>
        <translation>ランチャーウィンドウの角の丸みの半径（ピクセル単位）。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>e.g. 10</source>
        <translation>例: 10</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Border width</source>
        <translation>枠線の太さ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Thickness of the launcher window border, in pixels.</source>
        <translation>ランチャーウィンドウの枠線の太さ（ピクセル単位）。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>e.g. 3</source>
        <translation>例: 3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Shadow size</source>
        <translation>影のサイズ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Size of the drop shadow cast by the launcher window, in pixels.</source>
        <translation>ランチャーウィンドウのドロップシャドウのサイズ（ピクセル単位）。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>e.g. 12</source>
        <translation>例: 12</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Native font rendering</source>
        <translation>ネイティブフォントレンダリング</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the platform&apos;s native text rendering for system-consistent text. Disable for Qt distance-field rendering (usually faster). May require reopening Vicinae to fully apply.</source>
        <translation>プラットフォーム固有のテキストレンダリングを使用して、システムと統一感のある文字を表示します。無効にすると Qt のディスタンスフィールドレンダリング（通常より高速）になります。完全に適用するには Vicinae の再起動が必要になる場合があります。</translation>
    </message>
</context>
<context>
    <name>AppleShortcutRootItem</name>
    <message>
        <location filename="../src/root-search/apple-shortcuts/apple-shortcut-root-provider.cpp" line="+66"/>
        <location line="+3"/>
        <source>Apple Shortcut</source>
        <translation>Apple Shortcut</translation>
    </message>
</context>
<context>
    <name>AppleShortcutRootProvider</name>
    <message>
        <location line="+30"/>
        <source>Could not load Apple Shortcuts</source>
        <translation>Apple Shortcuts を読み込めませんでした</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Apple Shortcuts</source>
        <translation>Apple Shortcuts</translation>
    </message>
</context>
<context>
    <name>AppleShortcuts</name>
    <message>
        <location filename="../src/services/apple-shortcuts/apple-shortcuts.mm" line="+36"/>
        <source>Allow Vicinae to control Shortcuts Events in System Settings &gt; Privacy &amp; Security &gt; Automation.</source>
        <translation>「システム設定」＞「プライバシーとセキュリティ」＞「オートメーション」で、Vicinae による「Shortcuts Events」の制御を許可してください。</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+40"/>
        <source>Shortcuts Events is unavailable.</source>
        <translation>Shortcuts Events が利用できません。</translation>
    </message>
    <message>
        <location line="-30"/>
        <source>Could not read Apple Shortcuts.</source>
        <translation>Apple Shortcuts を読み取れませんでした。</translation>
    </message>
</context>
<context>
    <name>AttachmentCard</name>
    <message>
        <location filename="../src/ui/qml/attachments/AttachmentCard.qml" line="+82"/>
        <source>Preparing…</source>
        <translation>準備中…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Remove %1</source>
        <translation>%1 を削除</translation>
    </message>
</context>
<context>
    <name>AttachmentContent</name>
    <message>
        <location filename="../src/ui/quick/attachment-content.cpp" line="+33"/>
        <source>Show in Finder</source>
        <translation>Finder で表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show in File Explorer</source>
        <translation>エクスプローラーで表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show in File Manager</source>
        <translation>ファイルマネージャーで表示</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Could not open the attachment.</source>
        <translation>添付ファイルを開けませんでした。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The file is no longer available.</source>
        <translation>ファイルは現在利用できません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not copy the link.</source>
        <translation>リンクをコピーできませんでした。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The original file is no longer available.</source>
        <translation>元のファイルは現在利用できません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not copy the file.</source>
        <translation>ファイルをコピーできませんでした。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Could not copy the attachment contents.</source>
        <translation>添付ファイルの内容をコピーできませんでした。</translation>
    </message>
</context>
<context>
    <name>AttachmentDropArea</name>
    <message>
        <location filename="../src/ui/qml/attachments/AttachmentDropArea.qml" line="+26"/>
        <source>Drop images or text files</source>
        <translation>画像またはテキストファイルをドロップ</translation>
    </message>
</context>
<context>
    <name>AttachmentMenu</name>
    <message>
        <location filename="../src/ui/qml/attachments/AttachmentMenu.qml" line="+16"/>
        <source>Open</source>
        <translation>開く</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Preview Image</source>
        <translation>画像をプレビュー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy File</source>
        <translation>ファイルをコピー</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Copy Link</source>
        <translation>リンクをコピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Image</source>
        <translation>画像をコピー</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy Text</source>
        <translation>テキストをコピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Remove Attachment</source>
        <translation>添付ファイルを削除</translation>
    </message>
</context>
<context>
    <name>AttachmentModel</name>
    <message>
        <location filename="../src/ui/quick/attachment-model.cpp" line="+60"/>
        <source>You can attach up to %1 files per message.</source>
        <translation>1 件のメッセージにつき最大 %1 個のファイルを添付できます。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Text attachments must total less than %1 KB per message.</source>
        <translation>1 件のメッセージあたりのテキスト添付ファイルは合計 %1 KB 未満にする必要があります。</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+27"/>
        <source>Pasted image</source>
        <translation>貼り付けた画像</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>This image could not be read.</source>
        <translation>この画像を読み込めませんでした。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This image could not be prepared.</source>
        <translation>この画像を準備できませんでした。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Choose an image or a text file.</source>
        <translation>画像またはテキストファイルを選択してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file could not be opened.</source>
        <translation>このファイルを開けませんでした。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Files must be smaller than %1 MB.</source>
        <translation>ファイルサイズは %1 MB 未満にする必要があります。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file could not be read.</source>
        <translation>このファイルを読み込めませんでした。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This file is too large.</source>
        <translation>このファイルは大きすぎます。</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+8"/>
        <source>Only images and UTF-8 text files are supported.</source>
        <translation>画像および UTF-8 テキストファイルのみ対応しています。</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Text files must be smaller than %1 KB.</source>
        <translation>テキストファイルは %1 KB 未満にする必要があります。</translation>
    </message>
</context>
<context>
    <name>AudioCppFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+64"/>
        <source>Keep models loaded</source>
        <translation>モデルをメモリに保持</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How long a model stays in memory after its last use.</source>
        <translation>最後に使用してからモデルをメモリに保持する時間。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unload immediately</source>
        <translation>すぐにアンロード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 minute</source>
        <translation>1 分</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5 minutes</source>
        <translation>5 分</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>15 minutes</source>
        <translation>15 分</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Until Vicinae quits</source>
        <translation>Vicinae を終了するまで</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Run models on</source>
        <translation>モデルの実行先</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Falls back to the CPU when no compatible GPU is available.</source>
        <translation>互換性のある GPU が利用できない場合は CPU にフォールバックします。</translation>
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
        <location filename="../src/builtins/vicinae/manage-fallback-model.hpp" line="+49"/>
        <source>Available</source>
        <translation>利用可能</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-model.cpp" line="+50"/>
        <source>Enable fallback</source>
        <translation>フォールバックを有効にする</translation>
    </message>
</context>
<context>
    <name>BashRun</name>
    <message>
        <location filename="../src/builtins/system/bash-tool.cpp" line="+59"/>
        <source>Command timed out.</source>
        <translation>コマンドがタイムアウトしました。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not start Bash: %1</source>
        <translation>Bash を起動できませんでした: %1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Command cancelled.</source>
        <translation>コマンドがキャンセルされました。</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>
[Output truncated at 64 KiB]</source>
        <translation>
[出力が 64 KiB で切り捨てられました]</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command crashed.</source>
        <translation>コマンドがクラッシュしました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Exit code %1</source>
        <translation>終了コード %1</translation>
    </message>
</context>
<context>
    <name>BashTool</name>
    <message>
        <location line="+64"/>
        <source>Enter a Bash command without NUL characters.</source>
        <translation>NUL 文字を含まない Bash コマンドを入力してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The timeout must be between 1 and 120000 milliseconds.</source>
        <translation>タイムアウトは 1〜120000 ミリ秒の間で指定してください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The working directory must be an existing absolute path.</source>
        <translation>作業ディレクトリは存在する絶対パスである必要があります。</translation>
    </message>
</context>
<context>
    <name>BringToWorkspaceAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="+72"/>
        <source>Bring to current workspace</source>
        <translation>現在のワークスペースへ移動</translation>
    </message>
</context>
<context>
    <name>BrowseAppsPreferences</name>
    <message>
        <location filename="../src/builtins/system/browse-apps-preferences.hpp" line="+13"/>
        <source>Sort alphabetically</source>
        <translation>アルファベット順に並べ替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show hidden apps</source>
        <translation>非表示のアプリを表示</translation>
    </message>
</context>
<context>
    <name>BrowseAppsSection</name>
    <message>
        <location filename="../src/builtins/system/browse-apps-model.hpp" line="+32"/>
        <source>Applications ({count})</source>
        <translation>アプリケーション ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/browse-apps-model.cpp" line="+19"/>
        <source>Hidden</source>
        <translation>非表示</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open Application</source>
        <translation>アプリを開く</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copy App ID</source>
        <translation>アプリ ID をコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy App Location</source>
        <translation>アプリの場所をコピー</translation>
    </message>
</context>
<context>
    <name>BrowseAppsViewHost</name>
    <message>
        <location filename="../src/builtins/system/browse-apps-view-host.cpp" line="+13"/>
        <source>Search apps...</source>
        <translation>アプリを検索…</translation>
    </message>
</context>
<context>
    <name>BrowseFontsCommand</name>
    <message>
        <location filename="../src/builtins/font/browse-fonts-command.hpp" line="+8"/>
        <source>Search Fonts</source>
        <translation>フォントを検索</translation>
    </message>
</context>
<context>
    <name>BrowserBookmarksSection</name>
    <message>
        <location filename="../src/builtins/browser/browser-bookmarks-model.hpp" line="+21"/>
        <source>Bookmarks ({count})</source>
        <translation>ブックマーク ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/browser/browser-bookmarks-model.cpp" line="+38"/>
        <source>Copy URL</source>
        <translation>URL をコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Title</source>
        <translation>タイトルをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert to shortcut</source>
        <translation>ショートカットに変換</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Hide Details</source>
        <translation>詳細を非表示</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show Details</source>
        <translation>詳細を表示</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete Bookmark</source>
        <translation>ブックマークを削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete bookmark?</source>
        <translation>ブックマークを削除しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&quot;%1&quot; will be removed from your browser. This cannot be undone.</source>
        <translation>「%1」はブラウザから削除されます。この操作は取り消せません。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to delete bookmark: %1</source>
        <translation>ブックマークの削除に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Bookmark deleted</source>
        <translation>ブックマークを削除しました</translation>
    </message>
</context>
<context>
    <name>BrowserBookmarksView</name>
    <message>
        <location filename="../src/ui/qml/views/BrowserBookmarksView.qml" line="+27"/>
        <source>No results</source>
        <translation>結果なし</translation>
    </message>
</context>
<context>
    <name>BrowserBookmarksViewHost</name>
    <message>
        <location filename="../src/builtins/browser/browser-bookmarks-view-host.cpp" line="+59"/>
        <source>Search bookmarks...</source>
        <translation>ブックマークを検索…</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>All Bookmarks</source>
        <translation>すべてのブックマーク</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>Title</source>
        <translation>タイトル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Folder</source>
        <translation>フォルダ</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Added</source>
        <translation>追加日時</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Bookmark access needed</source>
        <translation>ブックマークへのアクセスが必要です</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browser extension update needed</source>
        <translation>ブラウザ拡張機能のアップデートが必要です</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No browser connected</source>
        <translation>ブラウザが接続されていません</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Allow the Vicinae browser extension to read your bookmarks. Your browser will ask you to confirm.</source>
        <translation>Vicinae ブラウザ拡張機能によるブックマークの読み取りを許可してください。ブラウザで確認ダイアログが表示されます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Update the Vicinae browser extension to search your bookmarks.</source>
        <translation>ブックマークを検索するには、Vicinae ブラウザ拡張機能をアップデートしてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You need to connect at least one browser to vicinae using the browser extension in order to use this command.</source>
        <translation>このコマンドを使用するには、ブラウザ拡張機能を使って少なくとも 1 つのブラウザを Vicinae に接続する必要があります。</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Allow in %1</source>
        <translation>%1 で許可</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to request access: %1</source>
        <translation>アクセス権のリクエストに失敗しました: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Check your browser to allow access</source>
        <translation>ブラウザを確認してアクセスを許可してください</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open documentation</source>
        <translation>ドキュメントを開く</translation>
    </message>
</context>
<context>
    <name>BrowserExtension</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.hpp" line="+12"/>
        <source>Browser Extension</source>
        <translation>ブラウザ拡張機能</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Browser extension related commands.</source>
        <translation>ブラウザ拡張機能に関連するコマンド。</translation>
    </message>
</context>
<context>
    <name>BrowserHistorySection</name>
    <message>
        <location filename="../src/builtins/browser/browser-history-model.hpp" line="+22"/>
        <source>History ({count}+)</source>
        <translation>履歴 ({count}+)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>History ({count})</source>
        <translation>履歴 ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/browser/browser-history-model.cpp" line="+36"/>
        <source>Copy URL</source>
        <translation>URL をコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Title</source>
        <translation>タイトルをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Convert to shortcut</source>
        <translation>ショートカットに変換</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Hide Details</source>
        <translation>詳細を非表示</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show Details</source>
        <translation>詳細を表示</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete from History</source>
        <translation>履歴から削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete from history?</source>
        <translation>履歴から削除しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Every visit to %1 will be removed from your browser history. This cannot be undone.</source>
        <translation>%1 へのすべての閲覧履歴がブラウザから削除されます。この操作は取り消せません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to delete from history: %1</source>
        <translation>履歴からの削除に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted from history</source>
        <translation>履歴から削除しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear Browser History</source>
        <translation>ブラウザ履歴を消去</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Browser is no longer connected</source>
        <translation>ブラウザとの接続が切れました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear all %1 history?</source>
        <translation>%1 の履歴をすべて消去しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your entire browsing history in %1 will be deleted. This cannot be undone.</source>
        <translation>%1 の閲覧履歴がすべて削除されます。この操作は取り消せません。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to clear history: %1</source>
        <translation>履歴の消去に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>History cleared</source>
        <translation>履歴を消去しました</translation>
    </message>
</context>
<context>
    <name>BrowserHistoryView</name>
    <message>
        <location filename="../src/ui/qml/views/BrowserHistoryView.qml" line="+27"/>
        <source>No results</source>
        <translation>結果なし</translation>
    </message>
</context>
<context>
    <name>BrowserHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/browser/browser-history-view-host.cpp" line="+31"/>
        <source>Search history...</source>
        <translation>履歴を検索…</translation>
    </message>
    <message>
        <location line="+104"/>
        <source>Title</source>
        <translation>タイトル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Last Visited</source>
        <translation>最終閲覧日時</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Visits</source>
        <translation>閲覧回数</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>History access needed</source>
        <translation>履歴へのアクセスが必要です</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browser extension update needed</source>
        <translation>ブラウザ拡張機能のアップデートが必要です</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No browser connected</source>
        <translation>ブラウザが接続されていません</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Allow the Vicinae browser extension to read your browsing history. Your browser will ask you to confirm.</source>
        <translation>Vicinae ブラウザ拡張機能による閲覧履歴の読み取りを許可してください。ブラウザで確認ダイアログが表示されます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Update the Vicinae browser extension to search your browsing history.</source>
        <translation>閲覧履歴を検索するには、Vicinae ブラウザ拡張機能をアップデートしてください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You need to connect at least one browser to vicinae using the browser extension in order to use this command.</source>
        <translation>このコマンドを使用するには、ブラウザ拡張機能を使って少なくとも 1 つのブラウザを Vicinae に接続する必要があります。</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Allow in %1</source>
        <translation>%1 で許可</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to request access: %1</source>
        <translation>アクセス権のリクエストに失敗しました: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Check your browser to allow access</source>
        <translation>ブラウザを確認してアクセスを許可してください</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open documentation</source>
        <translation>ドキュメントを開く</translation>
    </message>
</context>
<context>
    <name>BrowserTabActionGenerator</name>
    <message>
        <location filename="../src/actions/browser-tab-actions.hpp" line="+24"/>
        <source>Switch to tab</source>
        <translation>タブに切り替え</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to switch to tab: %1</source>
        <translation>タブの切り替えに失敗しました: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Convert to shortcut</source>
        <translation>ショートカットに変換</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Close tab</source>
        <translation>タブを閉じる</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to close tab: %1</source>
        <translation>タブを閉じられませんでした: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy URL</source>
        <translation>URL をコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Title</source>
        <translation>タイトルをコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy ID</source>
        <translation>ID をコピー</translation>
    </message>
</context>
<context>
    <name>BrowserTabProvider</name>
    <message>
        <location filename="../src/root-search/browser-tabs/browser-tabs-provider.hpp" line="+69"/>
        <source>Browser Tabs</source>
        <translation>ブラウザタブ</translation>
    </message>
</context>
<context>
    <name>BrowserTabRootItem</name>
    <message>
        <location line="-51"/>
        <source>Browser Tab</source>
        <translation>ブラウザタブ</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Tab</source>
        <translation>タブ</translation>
    </message>
</context>
<context>
    <name>BrowserTabsSection</name>
    <message>
        <location filename="../src/builtins/browser/browser-tabs-model.hpp" line="+22"/>
        <source>Playing Media ({count})</source>
        <translation>再生中のメディア ({count})</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tabs ({count})</source>
        <translation>タブ ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/browser/browser-tabs-model.cpp" line="+13"/>
        <source>Muted</source>
        <translation>ミュート</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Playing</source>
        <translation>再生中</translation>
    </message>
</context>
<context>
    <name>BrowserTabsViewHost</name>
    <message>
        <location filename="../src/builtins/browser/browser-tabs-view-host.cpp" line="+12"/>
        <source>Search, focus and close tabs</source>
        <translation>タブの検索、フォーカス、および閉じる操作</translation>
    </message>
</context>
<context>
    <name>BuiltinIconsSection</name>
    <message>
        <location filename="../src/builtins/vicinae/builtin-icons-model.hpp" line="+20"/>
        <source>Icons ({count})</source>
        <translation>アイコン ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/builtin-icons-model.cpp" line="+15"/>
        <source>Copy Icon Name</source>
        <translation>アイコン名をコピー</translation>
    </message>
</context>
<context>
    <name>BuiltinIconsViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/builtin-icons-view-host.cpp" line="+10"/>
        <source>Search icons...</source>
        <translation>アイコンを検索…</translation>
    </message>
</context>
<context>
    <name>CalcHistoryListView</name>
    <message>
        <location filename="../src/ui/qml/views/CalcHistoryListView.qml" line="+13"/>
        <source>No results</source>
        <translation>結果なし</translation>
    </message>
</context>
<context>
    <name>CalcHistorySection</name>
    <message>
        <location filename="../src/builtins/calculator/calc-history-model.cpp" line="+39"/>
        <source>Copy answer</source>
        <translation>答えをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy question</source>
        <translation>式をコピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy question and answer</source>
        <translation>式と答えをコピー</translation>
    </message>
</context>
<context>
    <name>CalcHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/calculator/calc-history-view-host.cpp" line="+92"/>
        <source>Search past calculations...</source>
        <translation>過去の計算を検索…</translation>
    </message>
</context>
<context>
    <name>CalcLiveSection</name>
    <message>
        <location filename="../src/builtins/calculator/calc-history-view-host.hpp" line="+28"/>
        <source>Calculator</source>
        <translation>計算機</translation>
    </message>
    <message>
        <location filename="../src/builtins/calculator/calc-history-view-host.cpp" line="-14"/>
        <source>Copy unformatted answer</source>
        <translation>書式なしの答えをコピー</translation>
    </message>
</context>
<context>
    <name>CalculatorExtension</name>
    <message>
        <location filename="../src/builtins/calculator/calculator-extension.hpp" line="+95"/>
        <source>Calculator</source>
        <translation>計算機</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Do maths, convert units or search past calculations...</source>
        <translation>計算、単位変換、過去の計算履歴の検索…</translation>
    </message>
</context>
<context>
    <name>CalculatorHistoryCommand</name>
    <message>
        <location line="-78"/>
        <source>Calculator history</source>
        <translation>計算履歴</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse past calculations. You need to copy the result of a calculation for it to be saved in history.</source>
        <translation>過去の計算を参照します。履歴に保存するには計算結果をコピーする必要があります。</translation>
    </message>
</context>
<context>
    <name>CalculatorPreferences</name>
    <message>
        <location line="+56"/>
        <source>Calculator Backend</source>
        <translation>計算機バックエンド</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Which backend to use to perform calculations</source>
        <translation>計算の実行に使用するバックエンド</translation>
    </message>
</context>
<context>
    <name>CalculatorRefreshRatesCommand</name>
    <message>
        <location line="-46"/>
        <source>Refresh Exchange Rates</source>
        <translation>為替レートを更新</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Refresh exchange rates used by the calculator to provide currency conversion features. Not all backends may support currency conversions or manually refreshing the rates.</source>
        <translation>通貨換算機能で計算機が使用する為替レートを更新します。バックエンドによっては通貨換算や手動更新に対応していない場合があります。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>%1 can&apos;t refresh rates</source>
        <translation>%1 はレートを更新できません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refreshing rates...</source>
        <translation>レートを更新中…</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Rates successfully refreshed</source>
        <translation>レートを更新しました</translation>
    </message>
</context>
<context>
    <name>CalculatorResultDelegate</name>
    <message>
        <location filename="../src/ui/qml/list/CalculatorResultDelegate.qml" line="+61"/>
        <source>Expression</source>
        <translation>式</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Result</source>
        <translation>結果</translation>
    </message>
</context>
<context>
    <name>CalculatorService</name>
    <message>
        <location filename="../src/services/calculator-service/calculator-service.cpp" line="+125"/>
        <source>Pinned</source>
        <translation>ピン留め</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Today</source>
        <translation>今日</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>This week</source>
        <translation>今週</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>This month</source>
        <translation>今月</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>This year</source>
        <translation>今年</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>A few years ago</source>
        <translation>数年前</translation>
    </message>
</context>
<context>
    <name>ChangeEmojiSkinToneAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+102"/>
        <source>%1 skin tone</source>
        <translation>%1 の肌の色</translation>
    </message>
</context>
<context>
    <name>ChatComposer</name>
    <message>
        <location filename="../src/ui/qml/controls/ChatComposer.qml" line="+221"/>
        <source>Attach images or text files</source>
        <translation>画像またはテキストファイルを添付</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Choose a model</source>
        <translation>モデルを選択</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Reasoning</source>
        <translation>推論</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reasoning effort: %1</source>
        <translation>推論レベル: %1</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Stop response</source>
        <translation>応答を停止</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Send message</source>
        <translation>メッセージを送信</translation>
    </message>
</context>
<context>
    <name>ChatConversation</name>
    <message>
        <location filename="../src/ui/qml/chat/ChatConversation.qml" line="+64"/>
        <source>Find in conversation…</source>
        <translation>会話内を検索…</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add an AI provider to start a conversation.</source>
        <translation>会話を始めるには AI プロバイダーを追加してください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Set up AI</source>
        <translation>AI を設定</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Ask anything…</source>
        <translation>何でも質問…</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ask a follow-up…</source>
        <translation>続けて質問…</translation>
    </message>
</context>
<context>
    <name>ChatDocumentBlock</name>
    <message numerus="yes">
        <location filename="../src/ui/qml/views/ChatDocumentBlock.qml" line="+130"/>
        <source>%n tool calls</source>
        <translation>
            <numerusform>%n 回のツール呼び出し</numerusform>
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
        <translation>思考中</translation>
    </message>
</context>
<context>
    <name>ChatGreeting</name>
    <message>
        <location filename="../src/ui/qml/views/ChatGreeting.qml" line="+13"/>
        <source>Hello</source>
        <translation>こんにちは</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Good morning</source>
        <translation>おはようございます</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Good afternoon</source>
        <translation>こんにちは</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Good evening</source>
        <translation>こんばんは</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Choose a model to start chatting.</source>
        <translation>チャットを始めるにはモデルを選択してください。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>What can I help with?</source>
        <translation>何かお手伝いできますか？</translation>
    </message>
</context>
<context>
    <name>ChatSession</name>
    <message>
        <location filename="../src/builtins/ai/chat-session.hpp" line="+84"/>
        <source>New chat</source>
        <translation>新しいチャット</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/chat-session.cpp" line="+77"/>
        <source>Read</source>
        <translation>読み取り</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Edit</source>
        <translation>編集</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move</source>
        <translation>移動</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search</source>
        <translation>検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run Command</source>
        <translation>コマンドを実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Think</source>
        <translation>思考</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fetch</source>
        <translation>取得</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Switch Mode</source>
        <translation>モードを切り替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool</source>
        <translation>ツール</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Load Tools</source>
        <translation>ツールを読み込み</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Could not open conversation.</source>
        <translation>会話を開けませんでした。</translation>
    </message>
    <message>
        <location line="+130"/>
        <source>This conversation was deleted.</source>
        <translation>この会話は削除されました。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose a model that supports images for this conversation.</source>
        <translation>この会話では画像に対応したモデルを選択してください。</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Reasoning effort</source>
        <translation>推論レベル</translation>
    </message>
    <message>
        <location line="+199"/>
        <source>Attachment</source>
        <translation>添付ファイル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview unavailable</source>
        <translation>プレビューを利用できません</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>File unavailable</source>
        <translation>ファイルを利用できません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>File</source>
        <translation>ファイル</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 · %2</source>
        <translation>%1 · %2</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>This response was interrupted.</source>
        <translation>この応答は中断されました。</translation>
    </message>
</context>
<context>
    <name>ChatSidebar</name>
    <message>
        <location filename="../src/ui/qml/chat/ChatSidebar.qml" line="+80"/>
        <source>Hide sidebar</source>
        <translation>サイドバーを非表示</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search conversations</source>
        <translation>会話を検索</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>New chat</source>
        <translation>新しいチャット</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Conversation title</source>
        <translation>会話のタイトル</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Rename…</source>
        <translation>名前を変更…</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Delete…</source>
        <translation>削除…</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Your conversations will appear here.</source>
        <translation>会話履歴がここに表示されます。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI settings</source>
        <translation>AI 設定</translation>
    </message>
</context>
<context>
    <name>ChatTranscript</name>
    <message>
        <location filename="../src/ui/qml/views/ChatTranscript.qml" line="+168"/>
        <source>Jump to latest</source>
        <translation>最新へ移動</translation>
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
        <translation>AI チャット — Vicinae</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Show sidebar</source>
        <translation>サイドバーを表示</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+19"/>
        <source>New chat</source>
        <translation>新しいチャット</translation>
    </message>
    <message>
        <location line="-18"/>
        <source>Conversation title</source>
        <translation>会話のタイトル</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Conversation actions</source>
        <translation>会話のアクション</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Dismiss</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Find in conversation…</source>
        <translation>会話内を検索…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename…</source>
        <translation>名前を変更…</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Delete…</source>
        <translation>削除…</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Delete conversation?</source>
        <translation>会話を削除しますか？</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>“%1” and its attachments will be permanently deleted.</source>
        <translation>「%1」と添付ファイルは完全に削除されます。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location filename="../src/ui/windows/chat-window.cpp" line="+158"/>
        <source>Could not delete conversation.</source>
        <translation>会話を削除できませんでした。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Could not open conversation search.</source>
        <translation>会話の検索を開けませんでした。</translation>
    </message>
</context>
<context>
    <name>ClearBrowserHistoryCommand</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="+128"/>
        <source>Clear Browser History</source>
        <translation>ブラウザ履歴を消去</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clear the browsing history of all connected browsers that allowed history access</source>
        <translation>履歴へのアクセスを許可している接続済みブラウザの閲覧履歴をすべて消去します</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>No browser connected</source>
        <translation>ブラウザが接続されていません</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>No browser allowed history access</source>
        <translation>履歴へのアクセスを許可しているブラウザがありません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear browser history?</source>
        <translation>ブラウザ履歴を消去しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your entire browsing history in %1 will be deleted. This cannot be undone.</source>
        <translation>%1 の閲覧履歴がすべて削除されます。この操作は取り消せません。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Failed to clear history: %1</source>
        <translation>履歴の消去に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>History cleared</source>
        <translation>履歴を消去しました</translation>
    </message>
</context>
<context>
    <name>ClearClipboardHistoryCommand</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-extension.cpp" line="+38"/>
        <source>Clear Clipboard History</source>
        <translation>クリップボード履歴を消去</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clear the clipboard history</source>
        <translation>クリップボード履歴を消去します</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Are you sure?</source>
        <translation>本当に実行しますか？</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Your clipboard history will be gone forever :(</source>
        <translation>クリップボード履歴は完全に失われます :(</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to clear clipboard history</source>
        <translation>クリップボード履歴の消去に失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clipboard history cleared</source>
        <translation>クリップボード履歴を消去しました</translation>
    </message>
</context>
<context>
    <name>ClipboardClearCommand</name>
    <message>
        <location line="-43"/>
        <source>Clear Current Clipboard Data</source>
        <translation>現在のクリップボードデータを消去</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clear the current content of the clipboard</source>
        <translation>クリップボードの現在の内容を消去します</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to clear clipboard</source>
        <translation>クリップボードの消去に失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clipboard cleared</source>
        <translation>クリップボードを消去しました</translation>
    </message>
</context>
<context>
    <name>ClipboardExtension</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-extension.hpp" line="+13"/>
        <source>Clipboard</source>
        <translation>クリップボード</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>System clipboard integration</source>
        <translation>システムクリップボード連携</translation>
    </message>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-extension.cpp" line="+37"/>
        <source>Search Clipboard History</source>
        <translation>クリップボード履歴を検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find entries in your clipboard history.</source>
        <translation>クリップボード履歴から項目を検索します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Read Clipboard Entry</source>
        <translation>クリップボード項目を読み取る</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the full text of a clipboard history entry.</source>
        <translation>クリップボード履歴項目の全文を読み取ります。</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryCommand</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-history-command.hpp" line="+12"/>
        <source>Clipboard History</source>
        <translation>クリップボード履歴</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse your clipboard&apos;s history, pin, edit and remove entries.</source>
        <translation>クリップボード履歴の参照、ピン留め、編集、削除を行います。</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryPreferences</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-preferences.hpp" line="+137"/>
        <source>Default Action</source>
        <translation>デフォルトアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default action to perform on pressing return. Paste is only available if your environment supports it.</source>
        <translation>Return キーを押したときに実行するデフォルトアクション。貼り付けは環境が対応している場合のみ利用できます。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Paste</source>
        <translation>貼り付け</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
</context>
<context>
    <name>ClipboardHistorySection</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-model.cpp" line="+43"/>
        <source>Failed to read clipboard data</source>
        <translation>クリップボードデータの読み取りに失敗しました</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Open Settings</source>
        <translation>設定を開く</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Open</source>
        <translation>開く</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryView</name>
    <message>
        <location filename="../src/ui/qml/views/ClipboardHistoryView.qml" line="+205"/>
        <source>Type</source>
        <translation>種類</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Size</source>
        <translation>サイズ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied at</source>
        <translation>コピー日時</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>Preview not available for this content type</source>
        <translation>このコンテンツ形式のプレビューは利用できません</translation>
    </message>
</context>
<context>
    <name>ClipboardHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-view-host.hpp" line="+106"/>
        <source>Loading...</source>
        <translation>読み込み中…</translation>
    </message>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-view-host.cpp" line="+75"/>
        <source>All</source>
        <translation>すべて</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Text</source>
        <translation>テキスト</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Images</source>
        <translation>画像</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Links</source>
        <translation>リンク</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Files</source>
        <translation>ファイル</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Browse clipboard history...</source>
        <translation>クリップボード履歴を参照…</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clipboard monitoring unavailable</source>
        <translation>クリップボードの監視は利用できません</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Pause clipboard</source>
        <translation>クリップボードを一時停止</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Resume clipboard</source>
        <translation>クリップボードを再開</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n Items</source>
        <translation>
            <numerusform>%n 件のアイテム</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Decryption failed</source>
        <translation>復号に失敗しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Vicinae could not decrypt the data for this selection. It was most likely encrypted with a different key and cannot be recovered. You can remove this entry from the history.</source>
        <translation>Vicinae はこの選択データの復号に失敗しました。別のキーで暗号化された可能性が高く、復元できません。この項目を履歴から削除できます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Data unavailable</source>
        <translation>データを利用できません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The data for this selection could not be found on disk.</source>
        <translation>この選択データがディスク上に見つかりませんでした。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data is encrypted</source>
        <translation>データは暗号化されています</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data for this selection was previously encrypted but the clipboard is not currently configured to use encryption. You should be able to fix this by enabling it in the settings.</source>
        <translation>この選択データは以前暗号化されていましたが、現在クリップボードで暗号化が無効になっています。設定で暗号化を有効にすると修正できます。</translation>
    </message>
</context>
<context>
    <name>ClipboardPreferences</name>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-preferences.hpp" line="-79"/>
        <source>Clipboard monitoring</source>
        <translation>クリップボード監視</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Whether new clipboard selections are appended to the history</source>
        <translation>新しいクリップボードの選択内容を履歴に追加するかどうか</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Ignore Passwords</source>
        <translation>パスワードを無視</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ignore selections that can be identified as a password. May not work with all apps.</source>
        <translation>パスワードとして識別された選択内容を無視します。すべてのアプリで動作するとは限りません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Preserve tagged</source>
        <translation>タグ付きを保持</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Never evict or mass delete selections that have been explicitly tagged (pinned, custom keyword)</source>
        <translation>明示的にタグ付けされた選択内容（ピン留め、カスタムキーワード）を自動削除や一括削除から除外します</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Excluded apps</source>
        <translation>除外するアプリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Never add selections copied from these apps to the history</source>
        <translation>これらのアプリからコピーされた選択内容を履歴に追加しません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Eviction threshold</source>
        <translation>自動削除までの期間</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically delete selections older than this threshold</source>
        <translation>この期間より古い選択内容を自動的に削除します</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Never</source>
        <translation>しない</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>15 minutes</source>
        <translation>15 分</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 hour</source>
        <translation>1 時間</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 day</source>
        <translation>1 日</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 week</source>
        <translation>1 週間</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 month</source>
        <translation>1 か月</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 year</source>
        <translation>1 年</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Erase on startup</source>
        <translation>起動時に消去</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Erase clipboard history every time the vicinae server is started</source>
        <translation>Vicinae サーバーの起動時に毎回クリップボード履歴を消去します</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Image tagging model</source>
        <translation>画像タグ付けモデル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model used to automatically title and tag copied images</source>
        <translation>コピーされた画像に自動でタイトルとタグを付けるために使用するモデル</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>None</source>
        <translation>なし</translation>
    </message>
</context>
<context>
    <name>ClipboardService</name>
    <message>
        <location filename="../src/services/clipboard/clipboard-service.cpp" line="+596"/>
        <source>Image (%1x%2)</source>
        <translation>画像 (%1x%2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Image</source>
        <translation>画像</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown</source>
        <translation>不明</translation>
    </message>
</context>
<context>
    <name>CloseWindowAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="-37"/>
        <source>Close window</source>
        <translation>ウィンドウを閉じる</translation>
    </message>
</context>
<context>
    <name>CommandLineSection</name>
    <message>
        <location filename="../src/builtins/system/system-run-model.hpp" line="+49"/>
        <source>Execute query</source>
        <translation>クエリを実行</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/system-run-model.cpp" line="+38"/>
        <source>Open in %1 (hold)</source>
        <translation>%1 で開く（長押し）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open in %1</source>
        <translation>%1 で開く</translation>
    </message>
</context>
<context>
    <name>CommandListView</name>
    <message>
        <location filename="../src/ui/qml/views/CommandListView.qml" line="+13"/>
        <source>No results</source>
        <translation>結果なし</translation>
    </message>
</context>
<context>
    <name>CommandRootItem</name>
    <message>
        <location filename="../src/root-search/extensions/extension-root-provider.cpp" line="+28"/>
        <location line="+49"/>
        <source>Command</source>
        <translation>コマンド</translation>
    </message>
    <message>
        <location line="-44"/>
        <location line="+28"/>
        <source>Open command</source>
        <translation>コマンドを開く</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>Copy extension path</source>
        <translation>拡張機能のパスをコピー</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Internal Command</source>
        <translation>内部コマンド</translation>
    </message>
</context>
<context>
    <name>CompletionPopup</name>
    <message>
        <location filename="../src/ui/qml/controls/CompletionPopup.qml" line="+15"/>
        <source>Filter...</source>
        <translation>フィルター…</translation>
    </message>
</context>
<context>
    <name>ConfigGlobalShortcuts</name>
    <message>
        <location filename="../src/services/global-shortcuts/config-global-shortcuts.cpp" line="+25"/>
        <source>Toggle Vicinae</source>
        <translation>Vicinae を切り替え</translation>
    </message>
</context>
<context>
    <name>ConversationHistoryCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-36"/>
        <source>Browse AI Conversations</source>
        <translation>AI の会話を参照</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reopen and continue previous AI conversations.</source>
        <translation>過去の AI との会話をもう一度開いて続けます。</translation>
    </message>
</context>
<context>
    <name>ConversationHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/ai/conversation-history-view-host.hpp" line="+30"/>
        <source>Filter conversations...</source>
        <translation>会話をフィルター…</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open Conversation</source>
        <translation>会話を開く</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Delete Conversation</source>
        <translation>会話を削除</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not delete conversation.</source>
        <translation>会話を削除できませんでした。</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Could not load conversations.</source>
        <translation>会話を読み込めませんでした。</translation>
    </message>
</context>
<context>
    <name>ConversationListModel</name>
    <message>
        <location filename="../src/builtins/ai/conversation-list-model.cpp" line="+29"/>
        <source>Today</source>
        <translation>今日</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yesterday</source>
        <translation>昨日</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Previous 7 days</source>
        <translation>過去 7 日間</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Older</source>
        <translation>それ以前</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Could not load conversations.</source>
        <translation>会話を読み込めませんでした。</translation>
    </message>
</context>
<context>
    <name>ConversationStore</name>
    <message>
        <location filename="../src/server.cpp" line="+450"/>
        <source>Could not save conversation.</source>
        <translation>会話を保存できませんでした。</translation>
    </message>
    <message>
        <location filename="../src/services/ai/conversation-store.cpp" line="+355"/>
        <source>Tool execution was interrupted; no result was recorded.</source>
        <translation>ツールの実行が中断されたため、結果は記録されませんでした。</translation>
    </message>
</context>
<context>
    <name>CopyCalculatorAnswerAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+29"/>
        <source>Answer copied to clipboard</source>
        <translation>計算結果をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to copy answer</source>
        <translation>計算結果のコピーに失敗しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy Result</source>
        <translation>結果をコピー</translation>
    </message>
</context>
<context>
    <name>CopyCalculatorQuestionAndAnswerAction</name>
    <message>
        <location line="+18"/>
        <source>Answer copied to clipboard</source>
        <translation>計算結果をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to copy answer</source>
        <translation>計算結果のコピーに失敗しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy Question And Answer</source>
        <translation>計算式と結果をコピー</translation>
    </message>
</context>
<context>
    <name>CopyClipboardSelection</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+33"/>
        <source>Selection copied to clipboard</source>
        <translation>選択項目をクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to copy to clipboard</source>
        <translation>クリップボードへのコピーに失敗しました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy to clipboard</source>
        <translation>クリップボードにコピー</translation>
    </message>
</context>
<context>
    <name>CopyItemDeeplink</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="+99"/>
        <source>Deeplink copied in clipboard</source>
        <translation>ディープリンクをクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Deeplink</source>
        <translation>ディープリンクをコピー</translation>
    </message>
</context>
<context>
    <name>CopyShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="+269"/>
        <source>Copied to clipboard</source>
        <translation>クリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy shortcut</source>
        <translation>ショートカットをコピー</translation>
    </message>
</context>
<context>
    <name>CopyToClipboardAction</name>
    <message>
        <location filename="../src/actions/clipboard-actions.hpp" line="+21"/>
        <source>Copied to clipboard</source>
        <translation>クリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy to clipboard</source>
        <translation>クリップボードにコピー</translation>
    </message>
</context>
<context>
    <name>CreateAiCommandCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="+22"/>
        <source>Create AI Command</source>
        <translation>AI コマンドを作成</translation>
    </message>
</context>
<context>
    <name>CreateDictationStyleCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+46"/>
        <source>Create Dictation Style</source>
        <translation>音声入力スタイルを作成</translation>
    </message>
</context>
<context>
    <name>CreateExtensionCommand</name>
    <message>
        <location filename="../src/builtins/developer/developer-extension.hpp" line="+10"/>
        <source>Create Extension</source>
        <translation>拡張機能を作成</translation>
    </message>
</context>
<context>
    <name>CreateExtensionFormView</name>
    <message>
        <location filename="../src/ui/qml/views/CreateExtensionFormView.qml" line="+16"/>
        <source>Author</source>
        <translation>作成者</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>If you plan on submitting your extension to the &lt;a href=&quot;vicinae://launch/core/store&quot;&gt;Vicinae store&lt;/a&gt;, this must exactly match your GitHub handle. Otherwise, you can set it to anything.</source>
        <translation>&lt;a href=&quot;vicinae://launch/core/store&quot;&gt;Vicinae ストア&lt;/a&gt;に拡張機能を公開する予定がある場合は、GitHub ハンドルと完全に一致させる必要があります。それ以外の場合は任意の値を設定できます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Username</source>
        <translation>ユーザー名</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Extension Title</source>
        <translation>拡張機能のタイトル</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>My Extension</source>
        <translation>マイ拡張機能</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+43"/>
        <source>Description</source>
        <translation>説明</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>An extension that does super cool things</source>
        <translation>とても便利な機能を提供する拡張機能</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Location</source>
        <translation>場所</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Command Title</source>
        <translation>コマンドのタイトル</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>My Wonderful Command</source>
        <translation>素敵なコマンド</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>My command does this, and that...</source>
        <translation>さまざまな処理を行うコマンド...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Template</source>
        <translation>テンプレート</translation>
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
# 拡張機能の作成が完了しました

新しい拡張機能 %1 を `%2` に作成しました。

Vicinae がこの拡張機能のコマンドを認識するには、開発モードで少なくとも 1 回実行する必要があります:

```bash
cd &apos;%2&apos;
npm install
npm run dev
```

拡張機能の開発について詳しくは、[Vicinae ドキュメント](https://docs.vicinae.com/)をご覧ください。
</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Open in %1</source>
        <translation>%1 で開く</translation>
    </message>
</context>
<context>
    <name>CreateExtensionViewHost</name>
    <message>
        <location filename="../src/builtins/developer/create-extension-view-host.cpp" line="+37"/>
        <source>Create extension</source>
        <translation>拡張機能を作成</translation>
    </message>
    <message>
        <location line="+19"/>
        <location line="+4"/>
        <location line="+19"/>
        <location line="+5"/>
        <source>Min. 3 chars</source>
        <translation>3文字以上</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>Min. 16 chars</source>
        <translation>16文字以上</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Must exist</source>
        <translation>存在する必要があります</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Form has errors</source>
        <translation>フォームにエラーがあります</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Failed to create extension</source>
        <translation>拡張機能の作成に失敗しました</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Extension created!</source>
        <translation>拡張機能を作成しました！</translation>
    </message>
</context>
<context>
    <name>CreateNoteCommand</name>
    <message>
        <location filename="../src/builtins/notes/notes-extension.hpp" line="+17"/>
        <source>Create Note</source>
        <translation>メモを作成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write a Markdown note in a dedicated window.</source>
        <translation>専用ウィンドウで Markdown メモを作成します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Title</source>
        <translation>タイトル</translation>
    </message>
</context>
<context>
    <name>CreateShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-53"/>
        <source>Create shortcut</source>
        <translation>ショートカットを作成</translation>
    </message>
</context>
<context>
    <name>CreateShortcutCommand</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-extension.hpp" line="+13"/>
        <source>Create Shortcut</source>
        <translation>ショートカットを作成</translation>
    </message>
</context>
<context>
    <name>CreateShortcutFromActiveBrowserTabCommand</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="-133"/>
        <source>Create Shortcut from Active Tab</source>
        <translation>アクティブなタブからショートカットを作成</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Create a vicinae shortcut from the currently active browser tab. May yield unexpected results if many browsers are connected at once.</source>
        <translation>現在アクティブなブラウザタブから Vicinae ショートカットを作成します。複数のブラウザが同時に接続されている場合、予期しない結果になることがあります。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No active tab!</source>
        <translation>アクティブなタブがありません！</translation>
    </message>
</context>
<context>
    <name>CreateSnippetCommand</name>
    <message>
        <location filename="../src/builtins/snippet/create-snippet-command.hpp" line="+10"/>
        <source>Create Snippet</source>
        <translation>スニペットを作成</translation>
    </message>
</context>
<context>
    <name>CustomAgentFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-78"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>モデル一覧でのこのサーバーの表示名。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>サーバー URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The address of your llama-server instance.</source>
        <translation>llama-server インスタンスのアドレス。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only needed if the llama-server was started with an API key.</source>
        <translation>llama-server を API キー付きで起動した場合のみ必要です。</translation>
    </message>
</context>
<context>
    <name>DMenuSection</name>
    <message>
        <location filename="../src/ui/views/dmenu-model.cpp" line="+122"/>
        <source>Select entry</source>
        <translation>項目を選択</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Select entry (index)</source>
        <translation>項目を選択（インデックス）</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Pass search text</source>
        <translation>検索テキストを渡す</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select and copy entry</source>
        <translation>項目を選択してコピー</translation>
    </message>
</context>
<context>
    <name>DMenuView</name>
    <message>
        <location filename="../src/ui/qml/views/DMenuView.qml" line="+81"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Path</source>
        <translation>パス</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Type</source>
        <translation>種類</translation>
    </message>
</context>
<context>
    <name>DMenuViewHost</name>
    <message>
        <location filename="../src/ui/views/dmenu-view-host.cpp" line="+36"/>
        <source>Search entries...</source>
        <translation>項目を検索...</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>Pass search text</source>
        <translation>検索テキストを渡す</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Pass and copy search text</source>
        <translation>検索テキストを渡してコピー</translation>
    </message>
</context>
<context>
    <name>DetailListView</name>
    <message>
        <location filename="../src/ui/qml/views/DetailListView.qml" line="+32"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>DeveloperExtension</name>
    <message>
        <location filename="../src/builtins/developer/developer-extension.hpp" line="+12"/>
        <source>Developer</source>
        <translation>開発者</translation>
    </message>
</context>
<context>
    <name>DictationExtension</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+14"/>
        <source>Dictation</source>
        <translation>音声入力</translation>
    </message>
</context>
<context>
    <name>DictationHistoryCommand</name>
    <message>
        <location line="-49"/>
        <source>Dictation History</source>
        <translation>音声入力履歴</translation>
    </message>
</context>
<context>
    <name>DictationHistoryViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-history-view-host.hpp" line="+33"/>
        <source>Search dictations...</source>
        <translation>音声入力を検索...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No dictations yet</source>
        <translation>音声入力履歴はまだありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Everything you dictate shows up here.</source>
        <translation>音声入力した内容がすべてここに表示されます。</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Dictated at</source>
        <translation>音声入力日時</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Duration</source>
        <translation>時間</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Words</source>
        <translation>単語数</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Language</source>
        <translation>言語</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Auto-detected</source>
        <translation>自動検出</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Style</source>
        <translation>スタイル</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Snippet</source>
        <translation>スニペット</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Original</source>
        <translation>元のテキストをコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove Dictation</source>
        <translation>音声入力を削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove dictation</source>
        <translation>音声入力の削除に失敗しました</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Remove All Dictations</source>
        <translation>すべての音声入力を削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Remove all dictations?</source>
        <translation>すべての音声入力を削除しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your whole dictation history will be lost forever.</source>
        <translation>音声入力履歴がすべて完全に失われます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all</source>
        <translation>すべて削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dictation history cleared</source>
        <translation>音声入力履歴を消去しました</translation>
    </message>
</context>
<context>
    <name>DictationSession</name>
    <message>
        <location filename="../src/services/dictation/dictation-session.cpp" line="+34"/>
        <source>Used original text</source>
        <translation>元のテキストを使用しました</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cancel dictation</source>
        <translation>音声入力をキャンセル</translation>
    </message>
</context>
<context>
    <name>DictationStyleFormView</name>
    <message>
        <location filename="../src/ui/qml/views/DictationStyleFormView.qml" line="+29"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clean up</source>
        <translation>クリーンアップ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Instructions</source>
        <translation>指示</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Fix grammar and remove filler words. Keep my wording.</source>
        <translation>文法を修正し、フィラーを取り除いてください。言い回しは変えないでください。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Model</source>
        <translation>モデル</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Applications</source>
        <translation>アプリケーション</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Used when you finish dictating in one of these apps.</source>
        <translation>これらのアプリのいずれかで音声入力を完了したときに使用されます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>+ Add app…</source>
        <translation>+ アプリを追加…</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Used in apps that have no style of their own.</source>
        <translation>専用スタイルが設定されていないアプリで使用されます。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Use as default</source>
        <translation>デフォルトとして使用</translation>
    </message>
</context>
<context>
    <name>DictationStyleFormViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/style-form-view-host.cpp" line="+33"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>「%1」を編集</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create Dictation Style</source>
        <translation>音声入力スタイルを作成</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Save Style</source>
        <translation>スタイルを保存</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Create Style</source>
        <translation>スタイルを作成</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>%1 already uses %2</source>
        <translation>%1 はすでに %2 を使用しています</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Enter a name</source>
        <translation>名前を入力</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Another style has this name</source>
        <translation>同じ名前の別のスタイルがすでに存在します</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Describe how to rewrite the text</source>
        <translation>テキストの書き換え方法を指定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose a model</source>
        <translation>モデルを選択</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Failed to save style</source>
        <translation>スタイルの保存に失敗しました</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Style saved</source>
        <translation>スタイルを保存しました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Style created</source>
        <translation>スタイルを作成しました</translation>
    </message>
</context>
<context>
    <name>DictationStylesCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-extension.hpp" line="+22"/>
        <source>Manage Dictation Styles</source>
        <translation>音声入力スタイルを管理</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Have AI rewrite what you dictate, with a different style for each app.</source>
        <translation>音声入力した内容をアプリごとのスタイルで AI に書き換えさせます。</translation>
    </message>
</context>
<context>
    <name>DictationStylesViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/styles-view-host.hpp" line="+39"/>
        <source>Styles ({count})</source>
        <translation>スタイル ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/dictation/styles-view-host.cpp" line="+28"/>
        <source>Set up an AI provider</source>
        <translation>AI プロバイダーを設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation styles need a language model to rewrite your text. Add an AI provider in the settings.</source>
        <translation>音声入力スタイルでテキストを書き換えるには言語モデルが必要です。設定で AI プロバイダーを追加してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open AI Settings</source>
        <translation>AI 設定を開く</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Search styles...</source>
        <translation>スタイルを検索...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No styles yet</source>
        <translation>スタイルがまだありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a style to have AI rewrite what you dictate.</source>
        <translation>音声入力した内容を AI に書き換えさせるスタイルを作成します。</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Model unavailable</source>
        <translation>モデルを利用できません</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Default</source>
        <translation>デフォルト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Not in use</source>
        <translation>未使用</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Model</source>
        <translation>モデル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Unavailable</source>
        <translation>利用不可</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Applications</source>
        <translation>アプリケーション</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Edit Style</source>
        <translation>スタイルを編集</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+34"/>
        <source>Create Style</source>
        <translation>スタイルを作成</translation>
    </message>
    <message>
        <location line="-28"/>
        <source>Stop Using as Default</source>
        <translation>デフォルト設定を解除</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Use as Default</source>
        <translation>デフォルトとして使用</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete Style</source>
        <translation>スタイルを削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Delete &quot;%1&quot;?</source>
        <translation>「%1」を削除しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation will no longer use this style.</source>
        <translation>音声入力でこのスタイルは使用されなくなります。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to delete style</source>
        <translation>スタイルの削除に失敗しました</translation>
    </message>
</context>
<context>
    <name>DisableApplication</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="+8"/>
        <source>Disable item</source>
        <translation>項目を無効化</translation>
    </message>
</context>
<context>
    <name>DisableItemAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="+111"/>
        <source>Are you sure?</source>
        <translation>よろしいですか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You will need to go in the settings to manually re-enable it.</source>
        <translation>再度有効にするには、設定から手動で操作する必要があります。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Disable</source>
        <translation>無効にする</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Item disabled</source>
        <translation>項目を無効にしました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to disable</source>
        <translation>無効化に失敗しました</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Disable item</source>
        <translation>項目を無効化</translation>
    </message>
</context>
<context>
    <name>DismissNewsAction</name>
    <message>
        <location filename="../src/services/news/news-service.cpp" line="+34"/>
        <source>Dismiss</source>
        <translation>閉じる</translation>
    </message>
</context>
<context>
    <name>DocumentFindBar</name>
    <message>
        <location filename="../src/ui/qml/document/DocumentFindBar.qml" line="+10"/>
        <source>Find in document…</source>
        <translation>ドキュメント内を検索…</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>%1 / %2</source>
        <translation>%1 / %2</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>No matches</source>
        <translation>一致なし</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Previous match</source>
        <translation>前の一致</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Next match</source>
        <translation>次の一致</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close find</source>
        <translation>検索を閉じる</translation>
    </message>
</context>
<context>
    <name>DocumentSelectionMenu</name>
    <message>
        <location filename="../src/ui/qml/document/DocumentSelectionMenu.qml" line="+10"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select All</source>
        <translation>すべて選択</translation>
    </message>
</context>
<context>
    <name>DuplicateShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-26"/>
        <source>Duplicate link</source>
        <translation>リンクを複製</translation>
    </message>
</context>
<context>
    <name>EditAppleShortcutAction</name>
    <message>
        <location filename="../src/root-search/apple-shortcuts/apple-shortcut-root-provider.cpp" line="-75"/>
        <source>Edit in Shortcuts</source>
        <translation>ショートカットで編集</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed to open shortcut</source>
        <translation>ショートカットを開けませんでした</translation>
    </message>
</context>
<context>
    <name>EditClipboardKeywordsAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+106"/>
        <source>Additional keywords that will be used to index this selection.</source>
        <translation>この選択項目のインデックス作成に使用する追加キーワード。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit keywords</source>
        <translation>キーワードを編集</translation>
    </message>
</context>
<context>
    <name>EditEmojiKeywordsAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+35"/>
        <source>Additional keywords that will be used to index this glyph</source>
        <translation>このグリフのインデックス作成に使用する追加キーワード</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Edit keyword</source>
        <translation>キーワードを編集</translation>
    </message>
</context>
<context>
    <name>EditKeywordsFormView</name>
    <message>
        <location filename="../src/ui/qml/views/EditKeywordsFormView.qml" line="+20"/>
        <source>Keywords</source>
        <translation>キーワード</translation>
    </message>
</context>
<context>
    <name>EditKeywordsViewHost</name>
    <message>
        <location filename="../src/ui/views/edit-keywords-view-host.cpp" line="+26"/>
        <source>Submit</source>
        <translation>送信</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Keywords edited</source>
        <translation>キーワードを更新しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Failed to edit keywords</source>
        <translation>キーワードの編集に失敗しました</translation>
    </message>
</context>
<context>
    <name>EditNoteTagsAction</name>
    <message>
        <location filename="../src/builtins/notes/notes-tags.hpp" line="+122"/>
        <source>Edit Tags…</source>
        <translation>タグを編集…</translation>
    </message>
</context>
<context>
    <name>EditShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-41"/>
        <source>Edit shortcut</source>
        <translation>ショートカットを編集</translation>
    </message>
</context>
<context>
    <name>EmojiGridModel</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.hpp" line="+68"/>
        <source>Search for emojis and symbols...</source>
        <translation>絵文字や記号を検索...</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+262"/>
        <source>Pinned</source>
        <translation>ピン留め</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recently used</source>
        <translation>最近使用した項目</translation>
    </message>
</context>
<context>
    <name>EmojiGridViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-view-host.hpp" line="+60"/>
        <source>All</source>
        <translation>すべて</translation>
    </message>
</context>
<context>
    <name>EmojiPreferences</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-preferences.hpp" line="+29"/>
        <source>Default Action</source>
        <translation>デフォルトのアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default action to perform on pressing return. Paste is only available if your environment supports it.</source>
        <translation>Return キーを押したときに実行するデフォルトのアクション。ペーストは環境が対応している場合のみ利用できます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste</source>
        <translation>ペースト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Skin tone</source>
        <translation>スキントーン</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skin tone to use for relevant emojis.</source>
        <translation>対象の絵文字に使用するスキントーン。</translation>
    </message>
</context>
<context>
    <name>EmptyView</name>
    <message>
        <location filename="../src/ui/qml/views/EmptyView.qml" line="+9"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>EnabledFallbackSection</name>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-model.hpp" line="-19"/>
        <source>Enabled</source>
        <translation>有効</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-model.cpp" line="-22"/>
        <source>Disable fallback</source>
        <translation>フォールバックを無効化</translation>
    </message>
</context>
<context>
    <name>Expansion</name>
    <message>
        <location filename="../src/services/snippet/snippet-db.hpp" line="+32"/>
        <source>Keyword cannot be empty</source>
        <translation>キーワードを入力してください</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keyword exceeds maximum length of %1</source>
        <translation>キーワードが最大文字数（%1）を超えています</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Keyword must only contain printable ASCII characters (no spaces)</source>
        <translation>キーワードには印字可能な ASCII 文字のみ使用できます（スペース不可）</translation>
    </message>
</context>
<context>
    <name>ExtensionBoilerplateGenerator</name>
    <message>
        <location filename="../src/services/extension-boilerplate-generator/extension-boilerplate-generator.cpp" line="+32"/>
        <source>Simple List</source>
        <translation>シンプルリスト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>List with Detail</source>
        <translation>詳細付きリスト</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Controlled List</source>
        <translation>制御付きリスト</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Simple Detail</source>
        <translation>シンプル詳細</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No View</source>
        <translation>ビューなし</translation>
    </message>
</context>
<context>
    <name>ExtensionCommandRuntime</name>
    <message>
        <location filename="../src/extension/extension-command-runtime.cpp" line="+61"/>
        <source>The command timed out.</source>
        <translation>コマンドがタイムアウトしました。</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Set the &quot;%1&quot; preference in extension settings first.</source>
        <translation>まず拡張機能設定で「%1」を設定してください。</translation>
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
        <translation># 拡張機能がクラッシュしました 💥

未処理の例外が発生したため、この拡張機能はクラッシュしました。

以下のスタックトレースをご確認ください。アクションメニューから直接コピーすることもできます。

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
        <translation>1つ以上の入力欄にエラーがあります</translation>
    </message>
</context>
<context>
    <name>ExtensionGridModel</name>
    <message>
        <location filename="../src/extension/views/extension-grid-model.cpp" line="+280"/>
        <source>Search...</source>
        <translation>検索...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>ExtensionGridView</name>
    <message>
        <location filename="../src/ui/qml/views/ExtensionGridView.qml" line="+11"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>ExtensionListModel</name>
    <message>
        <location filename="../src/extension/views/extension-list-model.cpp" line="+247"/>
        <source>Search...</source>
        <translation>検索...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>ExtensionSettingsModel</name>
    <message>
        <location filename="../src/ui/settings/extension-settings-model.cpp" line="+530"/>
        <source>Ask every time</source>
        <translation>毎回確認する</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always allow</source>
        <translation>常に許可</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Disabled</source>
        <translation>無効</translation>
    </message>
</context>
<context>
    <name>ExtensionSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/ExtensionSettingsPage.qml" line="+165"/>
        <source>Description</source>
        <translation>説明</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Preferences</source>
        <translation>環境設定</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Commands</source>
        <translation>コマンド</translation>
    </message>
    <message>
        <location line="+118"/>
        <source>Shortcut</source>
        <translation>ショートカット</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Add Alias</source>
        <translation>エイリアスを追加</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>Tools</source>
        <translation>ツール</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI tools are turned off in the AI extension settings. Your choices below are kept.</source>
        <translation>AI 拡張機能の設定で AI ツールが無効になっています。以下の設定内容は保持されます。</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Nothing to configure</source>
        <translation>設定項目はありません</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Commands and preferences will show up here once available.</source>
        <translation>利用可能なコマンドや環境設定がここに表示されます。</translation>
    </message>
</context>
<context>
    <name>ExtensionTool</name>
    <message>
        <location filename="../src/extension/extension-tool.cpp" line="+49"/>
        <source>Extension tools are not available.</source>
        <translation>拡張機能ツールは利用できません。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>The tool was cancelled.</source>
        <translation>ツールがキャンセルされました。</translation>
    </message>
</context>
<context>
    <name>ExtensionView</name>
    <message>
        <location filename="../src/ui/qml/views/ExtensionView.qml" line="+114"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>FileExtension</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="+107"/>
        <source>System files</source>
        <translation>システムファイル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Integrate with system files</source>
        <translation>システムファイルと連携</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Search Files</source>
        <translation>ファイルを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find files on your computer by name.</source>
        <translation>コンピュータ内のファイルを名前で検索します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Read File</source>
        <translation>ファイルを読み取る</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the content of a text file.</source>
        <translation>テキストファイルの内容を読み取ります。</translation>
    </message>
</context>
<context>
    <name>FilePickerDialog</name>
    <message>
        <location filename="../src/ui/qml/controls/FilePickerDialog.qml" line="+46"/>
        <source>Select files</source>
        <translation>ファイルを選択</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Select a file</source>
        <translation>ファイルを選択</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+7"/>
        <source>Select</source>
        <translation>選択</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Select a directory</source>
        <translation>ディレクトリを選択</translation>
    </message>
</context>
<context>
    <name>FilePreferences</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="-69"/>
        <source>Enabled</source>
        <translation>有効</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Whether to run the file indexer in the background. When turned off, the indexer process is stopped entirely and file search becomes unavailable until it is turned back on.</source>
        <translation>バックグラウンドでファイルインデクサーを実行するかどうか。オフにするとインデクサープロセスが完全に停止し、再度オンにするまでファイル検索は利用できなくなります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Search paths</source>
        <translation>検索パス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Directories that Vicinae will search</source>
        <translation>Vicinae が検索するディレクトリ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Excluded search paths</source>
        <translation>除外する検索パス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Directories to exclude from file indexing</source>
        <translation>ファイルインデックス作成から除外するディレクトリ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Search backend</source>
        <translation>検索バックエンド</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Automatic uses Everything when it is running and falls back to Windows Search otherwise.</source>
        <translation>「自動」では Everything が実行中の場合はそれを使用し、それ以外の場合は Windows Search にフォールバックします。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Automatic</source>
        <translation>自動</translation>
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
        <translation>Everything インスタンス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name of the Everything instance to connect to. Leave empty for the default instance, the Everything 1.5 alpha runs as &quot;1.5a&quot;.</source>
        <translation>接続先の Everything インスタンス名。デフォルトインスタンスの場合は空欄のままにしてください。Everything 1.5 alpha は「1.5a」として動作します。</translation>
    </message>
</context>
<context>
    <name>FilePreview</name>
    <message>
        <location filename="../src/ui/qml/detail/FilePreview.qml" line="+37"/>
        <source>Preview not available for this file type</source>
        <translation>このファイル形式はプレビューできません</translation>
    </message>
</context>
<context>
    <name>FocusWindowAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="-17"/>
        <source>Focus window</source>
        <translation>ウィンドウにフォーカス</translation>
    </message>
</context>
<context>
    <name>FontBrowserViewHost</name>
    <message>
        <location filename="../src/builtins/font/font-browser-view-host.hpp" line="+55"/>
        <source>All</source>
        <translation>すべて</translation>
    </message>
</context>
<context>
    <name>FontExtension</name>
    <message>
        <location filename="../src/builtins/font/font-extension.hpp" line="+9"/>
        <source>Font</source>
        <translation>フォント</translation>
    </message>
</context>
<context>
    <name>FontGridModel</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.hpp" line="+53"/>
        <source>Search fonts...</source>
        <translation>フォントを検索...</translation>
    </message>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="+152"/>
        <source>All Fonts (%1)</source>
        <translation>すべてのフォント (%1)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Results (%1)</source>
        <translation>検索結果 (%1)</translation>
    </message>
</context>
<context>
    <name>Footer</name>
    <message>
        <location filename="../src/ui/qml/launcher/Footer.qml" line="+62"/>
        <source>Actions</source>
        <translation>アクション</translation>
    </message>
</context>
<context>
    <name>ForceQuitAppAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+96"/>
        <source>Force Quit Application</source>
        <translation>アプリケーションを強制終了</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to force quit %1</source>
        <translation>%1 の強制終了に失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Force quit %1</source>
        <translation>%1 を強制終了</translation>
    </message>
</context>
<context>
    <name>ForgetTelemetryCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+178"/>
        <source>Forget Past Vicinae Telemetry</source>
        <translation>過去の Vicinae テレメトリを削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Asks the vicinae server to anonymize telemetry data that was sent with your vicinae instance ID attached. The ID is only linked to your vicinae install, which has no direct relationship with your system.</source>
        <translation>Vicinae インスタンス ID 付きで送信されたテレメトリデータを匿名化するよう Vicinae サーバーに要求します。この ID は Vicinae のインストール環境にのみ紐付いており、システムとは直接関係ありません。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Processing...</source>
        <translation>処理中...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Past telemetry was successfully detached from your vicinae user ID.</source>
        <translation>過去のテレメトリデータと Vicinae ユーザー ID の関連付けを解除しました。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to forget past telemetry data</source>
        <translation>過去のテレメトリデータの削除に失敗しました</translation>
    </message>
</context>
<context>
    <name>FormAppSelector</name>
    <message>
        <location filename="../src/ui/qml/form/FormAppSelector.qml" line="+15"/>
        <source>+ Restrict to app…</source>
        <translation>+ 対象アプリを指定…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All applications</source>
        <translation>すべてのアプリケーション</translation>
    </message>
    <message>
        <location line="+98"/>
        <source>Remove</source>
        <translation>削除</translation>
    </message>
</context>
<context>
    <name>FormFilePicker</name>
    <message>
        <location filename="../src/ui/qml/form/FormFilePicker.qml" line="+26"/>
        <location line="+72"/>
        <source>No directory selected</source>
        <translation>ディレクトリが選択されていません</translation>
    </message>
    <message>
        <location line="-72"/>
        <location line="+72"/>
        <source>No file selected</source>
        <translation>ファイルが選択されていません</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+124"/>
        <source>Remove</source>
        <translation>削除</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>+ Add folder…</source>
        <translation>+ フォルダを追加…</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>+ Add file…</source>
        <translation>+ ファイルを追加…</translation>
    </message>
</context>
<context>
    <name>FormPasswordInput</name>
    <message>
        <location filename="../src/ui/qml/form/FormPasswordInput.qml" line="+98"/>
        <source>Hide password</source>
        <translation>パスワードを隠す</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show password</source>
        <translation>パスワードを表示</translation>
    </message>
</context>
<context>
    <name>GeneralSettingsModel</name>
    <message>
        <location filename="../src/ui/settings/general-settings-model.cpp" line="+205"/>
        <location line="+12"/>
        <source>Automatic</source>
        <translation>自動</translation>
    </message>
    <message>
        <location line="-10"/>
        <location line="+15"/>
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+14"/>
        <source>Blurred</source>
        <translation>ぼかし</translation>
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
        <translation>ウィンドウマテリアル</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Themes</source>
        <translation>テーマ</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Fonts</source>
        <translation>フォント</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Icon Themes</source>
        <translation>アイコンテーマ</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Favicon Services</source>
        <translation>ファビコンサービス</translation>
    </message>
    <message>
        <location line="+13"/>
        <location line="+10"/>
        <source>Default</source>
        <translation>デフォルト</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Keybinding Schemes</source>
        <translation>キーバインドスキーム</translation>
    </message>
    <message>
        <location line="+48"/>
        <location line="+10"/>
        <source>System default</source>
        <translation>システムデフォルト</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Languages</source>
        <translation>言語</translation>
    </message>
    <message numerus="yes">
        <location line="+27"/>
        <source>After %n seconds</source>
        <translation>
            <numerusform>%n 秒後</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+9"/>
        <source>Immediately</source>
        <translation>即時</translation>
    </message>
    <message>
        <location line="-5"/>
        <location line="+7"/>
        <source>Never</source>
        <translation>しない</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Pop to root</source>
        <translation>ルートに戻る</translation>
    </message>
</context>
<context>
    <name>GeneralSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/GeneralSettingsPage.qml" line="+35"/>
        <source>Behavior</source>
        <translation>動作</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Launcher hotkey</source>
        <translation>ランチャーのホットキー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Global shortcut to toggle the Vicinae launcher.</source>
        <translation>Vicinae ランチャーを切り替えるグローバルショートカット。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Close on focus loss</source>
        <translation>フォーカスが外れたら閉じる</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Close on Escape</source>
        <translation>Escape で閉じる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pressing Escape closes the launcher instead of navigating one view back.</source>
        <translation>Escape を押したとき、1つ前の画面に戻るのではなくランチャーを閉じます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Pop to root search</source>
        <translation>ルート検索に戻る</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How long the launcher must stay closed before it resets to root search.</source>
        <translation>ランチャーを閉じてからルート検索にリセットされるまでの時間。</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+7"/>
        <source>Language</source>
        <translation>言語</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Requires restarting Vicinae to take effect.</source>
        <translation>変更を反映するには Vicinae の再起動が必要です。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Privacy</source>
        <translation>プライバシー</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Basic usage statistics</source>
        <translation>基本的な使用統計</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send basic system and vicinae installation information on startup to help improve Vicinae.</source>
        <translation>Vicinae の改善のため、起動時に基本的なシステム情報と Vicinae のインストール情報を送信します。</translation>
    </message>
</context>
<context>
    <name>GenericGridView</name>
    <message>
        <location filename="../src/ui/qml/views/GenericGridView.qml" line="+29"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>GenericListView</name>
    <message>
        <location filename="../src/ui/qml/views/GenericListView.qml" line="+26"/>
        <source>No results</source>
        <translation>結果がありません</translation>
    </message>
</context>
<context>
    <name>Gnome::Workspace</name>
    <message>
        <location filename="../src/services/window-manager/gnome/gnome-workspace.cpp" line="+18"/>
        <source>Workspace %1</source>
        <translation>ワークスペース %1</translation>
    </message>
</context>
<context>
    <name>GroqFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-83"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your OpenRouter API key. You can create one in your OpenRouter settings.</source>
        <translation>OpenRouter API キーです。OpenRouter の設定で作成できます。</translation>
    </message>
</context>
<context>
    <name>HeadlessCommandRunner</name>
    <message>
        <location filename="../src/extension/headless-command-runner.cpp" line="+12"/>
        <source>The extension runtime is not running.</source>
        <translation>拡張機能ランタイムが実行されていません。</translation>
    </message>
</context>
<context>
    <name>HibernateCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+125"/>
        <source>Hibernate System</source>
        <translation>システムを休止状態にする</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Suspend the system to disk. This turns off the system completely and saves its state on disk, to be restored on next boot.</source>
        <translation>システムをディスクにサスペンドします。電源を完全に切り、現在の状態をディスクに保存して次回起動時に復元します。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>System can&apos;t hibernate</source>
        <translation>システムを休止状態にできません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to hibernate</source>
        <translation>休止状態への移行に失敗しました</translation>
    </message>
</context>
<context>
    <name>HudWindow</name>
    <message>
        <location filename="../src/ui/qml/hud/HudWindow.qml" line="+31"/>
        <source>Dictation</source>
        <translation>音声入力</translation>
    </message>
    <message>
        <location line="+142"/>
        <source>Stop and transcribe</source>
        <translation>停止して文字起こし</translation>
    </message>
    <message>
        <location line="+76"/>
        <source>Rewriting</source>
        <translation>書き換え中</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Transcribing</source>
        <translation>文字起こし中</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Dismiss</source>
        <translation>閉じる</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Cancel dictation</source>
        <translation>音声入力をキャンセル</translation>
    </message>
</context>
<context>
    <name>IconBrowserCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+26"/>
        <source>Search Builtin Icons</source>
        <translation>組み込みアイコンを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search Vicinae builtin set of icons</source>
        <translation>Vicinae の組み込みアイコンセットを検索</translation>
    </message>
</context>
<context>
    <name>ImageViewer</name>
    <message>
        <location filename="../src/ui/qml/detail/ImageViewer.qml" line="+130"/>
        <source>Image unavailable</source>
        <translation>画像を利用できません</translation>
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
        <translation>ローカルストレージを調査</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Browse data stored in Vicinae&apos;s local storage. This includes data stored for builtin extensions as well as third-party extensions making use of the LocalStorage API.</source>
        <translation>Vicinae のローカルストレージに保存されたデータを閲覧します。組み込み拡張機能および LocalStorage API を使用するサードパーティ製拡張機能のデータが含まれます。</translation>
    </message>
</context>
<context>
    <name>InstallExtensionAction</name>
    <message>
        <location filename="../src/actions/extension-actions.cpp" line="+15"/>
        <source>Downloading extension...</source>
        <translation>拡張機能をダウンロード中…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to download extension</source>
        <translation>拡張機能のダウンロードに失敗しました</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to extract extension archive</source>
        <translation>拡張機能アーカイブの展開に失敗しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Extension installed</source>
        <translation>拡張機能をインストールしました</translation>
    </message>
    <message>
        <location filename="../src/actions/extension-actions.hpp" line="+28"/>
        <source>Install extension</source>
        <translation>拡張機能をインストール</translation>
    </message>
</context>
<context>
    <name>InstallUpdateAction</name>
    <message>
        <location filename="../src/services/update/update-service.cpp" line="+190"/>
        <source>Install Update</source>
        <translation>アップデートをインストール</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>An update is already in progress</source>
        <translation>アップデートはすでに進行中です</translation>
    </message>
</context>
<context>
    <name>InstalledExtensionsSection</name>
    <message>
        <location filename="../src/builtins/vicinae/installed-extensions-model.hpp" line="+18"/>
        <source>Installed Extensions ({count})</source>
        <translation>インストール済みの拡張機能 ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/installed-extensions-model.cpp" line="+38"/>
        <source>Local</source>
        <translation>ローカル</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Name</source>
        <translation>名前をコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy ID</source>
        <translation>ID をコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Path</source>
        <translation>パスをコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Author</source>
        <translation>作成者をコピー</translation>
    </message>
</context>
<context>
    <name>InstalledExtensionsViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/installed-extensions-view-host.cpp" line="+12"/>
        <source>Search extensions...</source>
        <translation>拡張機能を検索…</translation>
    </message>
</context>
<context>
    <name>InternalExtension</name>
    <message>
        <location filename="../src/builtins/internal/internal-extension.hpp" line="+12"/>
        <location line="+1"/>
        <source>Internal Commands</source>
        <translation>内部コマンド</translation>
    </message>
</context>
<context>
    <name>KdeSettingsRootItem</name>
    <message>
        <location filename="../src/root-search/kde-settings/kde-settings-root-provider.cpp" line="+13"/>
        <location line="+9"/>
        <source>KDE Settings</source>
        <translation>KDE 設定</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where</source>
        <translation>場所</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open in System Settings</source>
        <translation>システム設定で開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Module ID</source>
        <translation>モジュール ID をコピー</translation>
    </message>
</context>
<context>
    <name>KdeSettingsRootProvider</name>
    <message>
        <location line="+17"/>
        <source>KDE Settings</source>
        <translation>KDE 設定</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Modules of the KDE System Settings application.</source>
        <translation>KDE システム設定アプリのモジュールです。</translation>
    </message>
</context>
<context>
    <name>KeyboardBridge</name>
    <message>
        <location filename="../src/ui/bridges/keyboard-bridge.hpp" line="+60"/>
        <source>Modifier required</source>
        <translation>修飾キーが必要です</translation>
    </message>
</context>
<context>
    <name>LauncherStatusBarMacOS</name>
    <message>
        <location filename="../src/ui/qml/launcher/LauncherStatusBarMacOS.qml" line="+23"/>
        <location line="+5"/>
        <source>Vicinae menu</source>
        <translation>Vicinae メニュー</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Vicinae actions</source>
        <translation>Vicinae アクション</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Actions</source>
        <translation>アクション</translation>
    </message>
</context>
<context>
    <name>LauncherWindow</name>
    <message>
        <location filename="../src/ui/qml/launcher/LauncherWindow.qml" line="+52"/>
        <source>Vicinae Launcher</source>
        <translation>Vicinae ランチャー</translation>
    </message>
    <message>
        <location filename="../src/ui/windows/launcher-window.cpp" line="+939"/>
        <source>Open Settings</source>
        <translation>設定を開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keyboard Shortcuts</source>
        <translation>キーボードショートカット</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Extension Store</source>
        <translation>Extension Store</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Documentation</source>
        <translation>ドキュメント</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+5"/>
        <source>Opened in browser</source>
        <translation>ブラウザーで開きました</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Report a Bug</source>
        <translation>バグを報告</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>About Vicinae</source>
        <translation>Vicinae について</translation>
    </message>
</context>
<context>
    <name>LemonadeFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+113"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>モデル一覧でのこのサーバーの表示名です。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>サーバー URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The address of your audio.cpp server.</source>
        <translation>audio.cpp サーバーのアドレスです。</translation>
    </message>
</context>
<context>
    <name>LlamaCppFields</name>
    <message>
        <location line="-27"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>モデル一覧でのこのサーバーの表示名です。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>サーバー URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The address of your Lemonade server.</source>
        <translation>Lemonade サーバーのアドレスです。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only needed if the server was started with an API key.</source>
        <translation>サーバーが API キー付きで起動された場合のみ必要です。</translation>
    </message>
</context>
<context>
    <name>LocalStorageItemSection</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.hpp" line="+19"/>
        <source>Items ({count})</source>
        <translation>アイテム ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.cpp" line="+31"/>
        <source>Show value</source>
        <translation>値を表示</translation>
    </message>
</context>
<context>
    <name>LocalStorageItemViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-view-host.cpp" line="+26"/>
        <source>Search items...</source>
        <translation>アイテムを検索…</translation>
    </message>
</context>
<context>
    <name>LocalStorageNamespaceSection</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.hpp" line="-11"/>
        <source>Namespaces ({count})</source>
        <translation>名前空間 ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-model.cpp" line="-16"/>
        <source>Browse namespace</source>
        <translation>名前空間を閲覧</translation>
    </message>
</context>
<context>
    <name>LocalStorageViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/local-storage-view-host.cpp" line="-18"/>
        <source>Search namespaces...</source>
        <translation>名前空間を検索…</translation>
    </message>
</context>
<context>
    <name>LockCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-48"/>
        <source>Lock Session</source>
        <translation>セッションをロック</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lock the current user session</source>
        <translation>現在のユーザーセッションをロックします</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System can&apos;t lock</source>
        <translation>システムをロックできません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to lock</source>
        <translation>ロックに失敗しました</translation>
    </message>
</context>
<context>
    <name>LogOutCommand</name>
    <message>
        <location line="+176"/>
        <source>Log Out</source>
        <translation>ログアウト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Terminate the current user session. If you simply want to lock your session you should use &apos;Lock Session&apos; instead.</source>
        <translation>現在のユーザーセッションを終了します。セッションをロックするだけの場合は「セッションをロック」を使用してください。</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>System can&apos;t logout</source>
        <translation>システムからログアウトできません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to log out</source>
        <translation>ログアウトに失敗しました</translation>
    </message>
</context>
<context>
    <name>LongTextPreferenceDialog</name>
    <message>
        <location filename="../src/ui/qml/settings/LongTextPreferenceDialog.qml" line="+59"/>
        <source>%1 characters. Long text is sent with every message and costs more.</source>
        <translation>%1 文字。長いテキストはメッセージごとに送信されるためコストが増加します。</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n character(s)</source>
        <translation>
            <numerusform>%n 文字</numerusform>
        </translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
</context>
<context>
    <name>MacOSChatToolbar</name>
    <message>
        <location filename="../src/ui/quick/macos-chat-toolbar.mm" line="+205"/>
        <location line="+29"/>
        <source>Hide sidebar</source>
        <translation>サイドバーを隠す</translation>
    </message>
    <message>
        <location line="-28"/>
        <source>Search conversations</source>
        <translation>会話を検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New chat</source>
        <translation>新しいチャット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in conversation</source>
        <translation>会話内を検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Conversation actions</source>
        <translation>会話のアクション</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Show sidebar</source>
        <translation>サイドバーを表示</translation>
    </message>
</context>
<context>
    <name>MacOSGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/macos-global-shortcut-backend.cpp" line="+166"/>
        <location line="+44"/>
        <source>unsupported or invalid trigger</source>
        <translation>未対応または無効なトリガーです</translation>
    </message>
    <message>
        <location line="-36"/>
        <source>failed to register hot key (%1)</source>
        <translation>ホットキーの登録に失敗しました (%1)</translation>
    </message>
</context>
<context>
    <name>MacOSNotesToolbar</name>
    <message>
        <location filename="../src/ui/quick/macos-notes-toolbar.mm" line="+244"/>
        <source>Edit note</source>
        <translation>ノートを編集</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Side by side</source>
        <translation>並べて表示</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Preview note</source>
        <translation>ノートをプレビュー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Note</source>
        <translation>ノート内を検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create Note</source>
        <translation>ノートを作成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note Actions</source>
        <translation>ノートのアクション</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>View Mode</source>
        <translation>表示モード</translation>
    </message>
</context>
<context>
    <name>MacOSSettingsNavigation</name>
    <message>
        <location filename="../src/ui/quick/macos-settings-navigation.mm" line="+148"/>
        <location line="+5"/>
        <source>Back</source>
        <translation>戻る</translation>
    </message>
    <message>
        <location line="-2"/>
        <location line="+3"/>
        <source>Forward</source>
        <translation>進む</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Navigation</source>
        <translation>ナビゲーション</translation>
    </message>
</context>
<context>
    <name>MacSettingsRootItem</name>
    <message>
        <location filename="../src/root-search/macos-settings/macos-settings-root-provider.mm" line="+140"/>
        <location line="+9"/>
        <source>System Settings</source>
        <translation>システム設定</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bundle ID</source>
        <translation>バンドル ID</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Legacy ID</source>
        <translation>レガシー ID</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where</source>
        <translation>場所</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open %1 Settings</source>
        <translation>%1 設定を開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy URL</source>
        <translation>URL をコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Bundle ID</source>
        <translation>バンドル ID をコピー</translation>
    </message>
</context>
<context>
    <name>MacSettingsRootProvider</name>
    <message>
        <location line="+14"/>
        <source>System Settings</source>
        <translation>システム設定</translation>
    </message>
</context>
<context>
    <name>MacosScreenshotProvider</name>
    <message>
        <location filename="../src/services/screenshots/macos/macos-screenshot-provider.mm" line="+99"/>
        <source>Spotlight is unavailable. Showing screenshots and recordings from the screenshot folder.</source>
        <translation>Spotlight を利用できません。スクリーンショットフォルダーからスクリーンショットと画面収録を表示しています。</translation>
    </message>
</context>
<context>
    <name>MacosUpdateInstaller</name>
    <message>
        <location filename="../src/services/update/macos-update-installer.mm" line="+207"/>
        <source>This installation cannot update itself</source>
        <translation>このインストール形式では自己アップデートできません</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Mounting update image…</source>
        <translation>アップデートイメージをマウント中…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Failed to mount the update image</source>
        <translation>アップデートイメージのマウントに失敗しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not find the update image mount point</source>
        <translation>アップデートイメージのマウントポイントが見つかりませんでした</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Verifying update…</source>
        <translation>アップデートを検証中…</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Installing update…</source>
        <translation>アップデートをインストール中…</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to stage update: %1</source>
        <translation>アップデートの準備に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Failed to move the current app aside: %1</source>
        <translation>現在のアプリの退避に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to install the new app: %1</source>
        <translation>新しいアプリのインストールに失敗しました: %1</translation>
    </message>
</context>
<context>
    <name>ManageAiCommandsCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-11"/>
        <source>Manage AI Commands</source>
        <translation>AI コマンドを管理</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rewrite the selected text in any app with your own AI instructions.</source>
        <translation>任意のアプリで選択したテキストを独自の AI 指示で書き換えます。</translation>
    </message>
</context>
<context>
    <name>ManageFallbackActions</name>
    <message>
        <location filename="../src/actions/fallback-actions.hpp" line="+15"/>
        <source>Manage Fallback Actions</source>
        <translation>フォールバックアクションを管理</translation>
    </message>
</context>
<context>
    <name>ManageFallbackCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/configure-fallback-command.hpp" line="+11"/>
        <source>Configure Fallback Commands</source>
        <translation>フォールバックコマンドを設定</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Configure what commands are to be presented as fallback options when nothing matches the search in the root search.</source>
        <translation>ルート検索で一致する項目がない場合にフォールバック候補として表示するコマンドを設定します。</translation>
    </message>
</context>
<context>
    <name>ManageFallbackViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/manage-fallback-view-host.cpp" line="+12"/>
        <source>Search commands...</source>
        <translation>コマンドを検索…</translation>
    </message>
</context>
<context>
    <name>ManageShortcutsCommand</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-extension.hpp" line="+13"/>
        <source>Manage Shortcuts</source>
        <translation>ショートカットを管理</translation>
    </message>
</context>
<context>
    <name>ManageShortcutsSection</name>
    <message>
        <location filename="../src/builtins/shortcut/manage-shortcuts-model.hpp" line="+17"/>
        <source>Shortcuts ({count})</source>
        <translation>ショートカット ({count})</translation>
    </message>
</context>
<context>
    <name>ManageShortcutsViewHost</name>
    <message>
        <location filename="../src/builtins/shortcut/manage-shortcuts-view-host.cpp" line="+26"/>
        <source>Search shortcuts...</source>
        <translation>ショートカットを検索…</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Application</source>
        <translation>アプリケーション</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 (Default)</source>
        <translation>%1（デフォルト）</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Opened</source>
        <translation>開いた回数</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Last Opened</source>
        <translation>最後に開いた日時</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Never</source>
        <translation>なし</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Created at</source>
        <translation>作成日時</translation>
    </message>
</context>
<context>
    <name>ManageSnippetsCommand</name>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-command.hpp" line="+10"/>
        <source>Manage Snippets</source>
        <translation>スニペットを管理</translation>
    </message>
</context>
<context>
    <name>ManageSnippetsSection</name>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-model.hpp" line="+18"/>
        <source>Snippets ({count})</source>
        <translation>スニペット ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-model.cpp" line="+33"/>
        <source>Copy to clipboard</source>
        <translation>クリップボードにコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied to clipboard</source>
        <translation>クリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to copy to clipboard</source>
        <translation>クリップボードへのコピーに失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Edit snippet</source>
        <translation>スニペットを編集</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Duplicate snippet</source>
        <translation>スニペットを複製</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove snippet</source>
        <translation>スニペットを削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove snippet</source>
        <translation>スニペットの削除に失敗しました</translation>
    </message>
</context>
<context>
    <name>ManageSnippetsViewHost</name>
    <message>
        <location filename="../src/builtins/snippet/manage-snippets-view-host.cpp" line="+12"/>
        <source>No snippets</source>
        <translation>スニペットがありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a snippet to get started</source>
        <translation>スニペットを作成して始めましょう</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Search for snippets...</source>
        <translation>スニペットを検索…</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Text</source>
        <translation>テキスト</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>File</source>
        <translation>ファイル</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Type</source>
        <translation>種類</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Created at</source>
        <translation>作成日時</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Updated at</source>
        <translation>更新日時</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Keyword</source>
        <translation>キーワード</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Voice phrase</source>
        <translation>音声フレーズ</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Apps</source>
        <translation>アプリ</translation>
    </message>
    <message>
        <location line="+68"/>
        <source>Create snippet</source>
        <translation>スニペットを作成</translation>
    </message>
</context>
<context>
    <name>MarkItemAsFavorite</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="-80"/>
        <source>Mark as favorite</source>
        <translation>お気に入りに登録</translation>
    </message>
</context>
<context>
    <name>MarkdownEditor</name>
    <message>
        <location filename="../../lib/markdown-editor/MarkdownEditor.qml" line="+21"/>
        <source>Start writing…</source>
        <translation>入力を開始…</translation>
    </message>
    <message>
        <location line="+168"/>
        <source>Markdown editor</source>
        <translation>Markdown エディター</translation>
    </message>
</context>
<context>
    <name>MarkdownImageMenu</name>
    <message>
        <location filename="../src/ui/qml/markdown/MarkdownImageMenu.qml" line="+16"/>
        <source>Preview Image</source>
        <translation>画像をプレビュー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Image</source>
        <translation>画像をコピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open Link</source>
        <translation>リンクを開く</translation>
    </message>
</context>
<context>
    <name>MarkdownModel</name>
    <message>
        <location filename="../src/ui/quick/markdown-model.cpp" line="+887"/>
        <source>Could not copy the image.</source>
        <translation>画像をコピーできませんでした。</translation>
    </message>
</context>
<context>
    <name>MarkdownShowcase</name>
    <message>
        <location filename="../src/builtins/internal/markdown-showcase-command.hpp" line="+193"/>
        <source>Markdown Showcase</source>
        <translation>Markdown ショーケース</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Preview all supported markdown features</source>
        <translation>対応しているすべての Markdown 機能をプレビュー</translation>
    </message>
</context>
<context>
    <name>MarkdownShowcaseView</name>
    <message>
        <location line="-182"/>
        <source>Close</source>
        <translation>閉じる</translation>
    </message>
</context>
<context>
    <name>McpServer</name>
    <message>
        <location filename="../src/services/ai/mcp/mcp-server.cpp" line="+223"/>
        <source>The tool did not return a result.</source>
        <translation>ツールから結果が返されませんでした。</translation>
    </message>
</context>
<context>
    <name>MdCallout</name>
    <message>
        <location filename="../src/ui/qml/markdown/MdCallout.qml" line="+35"/>
        <source>Caution</source>
        <translation>注意</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Warning</source>
        <translation>警告</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Important</source>
        <translation>重要</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tip</source>
        <translation>ヒント</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Note</source>
        <translation>注記</translation>
    </message>
</context>
<context>
    <name>MdCodeBlock</name>
    <message>
        <location filename="../src/ui/qml/markdown/MdCodeBlock.qml" line="+60"/>
        <source>Copied!</source>
        <translation>コピーしました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
</context>
<context>
    <name>MdImage</name>
    <message>
        <location filename="../src/ui/qml/markdown/MdImage.qml" line="+43"/>
        <location line="+111"/>
        <source>Image</source>
        <translation>画像</translation>
    </message>
    <message>
        <location line="-110"/>
        <location line="+94"/>
        <source>Preview image</source>
        <translation>画像をプレビュー</translation>
    </message>
    <message>
        <location line="-60"/>
        <source>Image unavailable</source>
        <translation>画像を利用できません</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Click to preview. Drag to copy.</source>
        <translation>クリックでプレビュー、ドラッグでコピー。</translation>
    </message>
</context>
<context>
    <name>MediaExtension</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+324"/>
        <source>Media</source>
        <translation>メディア</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Control media playback and system audio</source>
        <translation>メディア再生とシステムオーディオを操作</translation>
    </message>
</context>
<context>
    <name>MenuBarMenuSection</name>
    <message>
        <location filename="../src/builtins/vicinae/menu-bar-search-view-host.hpp" line="+38"/>
        <source>Results ({count} items)</source>
        <translation>結果 ({count} 件)</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Run Menu Item</source>
        <translation>メニュー項目を実行</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open in Menu Bar</source>
        <translation>メニューバーで開く</translation>
    </message>
</context>
<context>
    <name>MenuBarSearchViewHost</name>
    <message>
        <location line="+22"/>
        <source>Filter by menu item title...</source>
        <translation>メニュー項目名で絞り込み…</translation>
    </message>
</context>
<context>
    <name>MissingPreferenceView</name>
    <message>
        <location filename="../src/ui/qml/views/MissingPreferenceView.qml" line="+30"/>
        <source>Welcome to %1</source>
        <translation>%1 へようこそ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Before you can use this command, you need to fill in the required preference fields below.</source>
        <translation>このコマンドを使用する前に、以下の必須設定項目を入力してください。</translation>
    </message>
    <message>
        <location line="+130"/>
        <source>Select an app…</source>
        <translation>アプリを選択…</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Add app…</source>
        <translation>アプリを追加…</translation>
    </message>
</context>
<context>
    <name>MissingPreferenceViewHost</name>
    <message>
        <location filename="../src/extension/views/missing-preference-view-host.cpp" line="+238"/>
        <source>Save preferences</source>
        <translation>設定を保存</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Please fill in all required fields</source>
        <translation>必須項目をすべて入力してください</translation>
    </message>
</context>
<context>
    <name>MistralFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-84"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How this server is shown in model lists.</source>
        <translation>モデル一覧でのこのサーバーの表示名です。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Server URL</source>
        <translation>サーバー URL</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Base URL of the OpenAI-compatible API, including the version prefix if the server has one.</source>
        <translation>OpenAI 互換 API のベース URL です（サーバーにバージョンプレフィックスがある場合はそれを含めます）。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Leave empty if the server does not require one.</source>
        <translation>サーバーで不要な場合は空欄のままにしてください。</translation>
    </message>
</context>
<context>
    <name>ModelDownload</name>
    <message>
        <location filename="../src/services/local-model-registry/model-download.cpp" line="+66"/>
        <source>Could not create %1: %2</source>
        <translation>%1 を作成できませんでした: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not open %1 for writing: %2</source>
        <translation>%1 を書き込み用に開けませんでした: %2</translation>
    </message>
    <message>
        <location line="+99"/>
        <source>Could not write %1: %2</source>
        <translation>%1 に書き込めませんでした: %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Server could not resume the download</source>
        <translation>サーバーがダウンロードを再開できませんでした</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rate limited by the server</source>
        <translation>サーバーのレート制限に達しました</translation>
    </message>
    <message numerus="yes">
        <location line="+17"/>
        <source>Gave up after %n attempt(s): %1</source>
        <translation>
            <numerusform>%n 回の試行後に中断しました: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Downloaded file has the wrong size (%1 instead of %2 bytes)</source>
        <translation>ダウンロードしたファイルのサイズが一致しません（%2 バイトではなく %1 バイト）</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Checksum mismatch, the downloaded file was discarded</source>
        <translation>チェックサムが一致しないため、ダウンロードしたファイルを破棄しました</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not move the download into place: %1</source>
        <translation>ダウンロードしたファイルを所定の位置に移動できませんでした: %1</translation>
    </message>
</context>
<context>
    <name>MoveFavoriteDownAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="+53"/>
        <source>Move down in favorites</source>
        <translation>お気に入りで下に移動</translation>
    </message>
</context>
<context>
    <name>MoveFavoriteUpAction</name>
    <message>
        <location line="-9"/>
        <source>Move up in favorites</source>
        <translation>お気に入りで上に移動</translation>
    </message>
</context>
<context>
    <name>NavigationController</name>
    <message>
        <location filename="../src/navigation-controller.cpp" line="+765"/>
        <source>Extension manager is not running</source>
        <translation>拡張機能マネージャーが実行されていません</translation>
    </message>
</context>
<context>
    <name>NewsService</name>
    <message>
        <location filename="../src/services/news/news-service.cpp" line="+68"/>
        <source>Telemetry</source>
        <translation>テレメトリー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>We now collect basic usage statistics on startup</source>
        <translation>起動時に基本的な使用状況統計を収集するようになりました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Learn more</source>
        <translation>詳細を見る</translation>
    </message>
</context>
<context>
    <name>NextTrackCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="-217"/>
        <location line="+26"/>
        <source>Next Track</source>
        <translation>次のトラック</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Skip to the next track</source>
        <translation>次のトラックへスキップ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>player</source>
        <translation>プレーヤー</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>%1 cannot skip to the next track</source>
        <translation>%1 は次のトラックにスキップできません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to skip to the next track</source>
        <translation>次のトラックへのスキップに失敗しました</translation>
    </message>
</context>
<context>
    <name>NoteTagsPanel</name>
    <message>
        <location filename="../src/builtins/notes/notes-tags.hpp" line="-54"/>
        <source>Type to create a tag</source>
        <translation>入力してタグを作成</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Filter or create a tag…</source>
        <translation>タグを絞り込むか作成…</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Create tag “%1”</source>
        <translation>タグ「%1」を作成</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Could not change tags. %1</source>
        <translation>タグを変更できませんでした。%1</translation>
    </message>
</context>
<context>
    <name>Notes::Store</name>
    <message>
        <location filename="../src/services/notes/notes-store.cpp" line="+71"/>
        <source>Untitled Note</source>
        <translation>名称未設定のノート</translation>
    </message>
    <message>
        <location line="+145"/>
        <source>This note already exists.</source>
        <translation>このノートはすでに存在します。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The default notes directory is unavailable or read-only. Choose another in Settings.</source>
        <translation>デフォルトのノート保存先ディレクトリが利用できないか読み取り専用です。設定から別の場所を選択してください。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This note was moved or deleted outside Vicinae. Save a copy to keep your changes.</source>
        <translation>このノートは Vicinae の外部で移動または削除されました。変更を保持するにはコピーを保存してください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This note is read-only. Save a copy to keep your changes.</source>
        <translation>このノートは読み取り専用です。変更を保持するにはコピーを保存してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This note changed outside Vicinae. Save a copy to keep your changes, or reload the file.</source>
        <translation>このノートは Vicinae の外部で変更されました。変更を保持するにはコピーを保存するか、ファイルを再読み込みしてください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not rename this note.</source>
        <translation>このノートの名前を変更できませんでした。</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>This note is read-only.</source>
        <translation>このノートは読み取り専用です。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>This note no longer exists.</source>
        <translation>このノートはすでに存在しません。</translation>
    </message>
    <message>
        <location filename="../src/services/notes/notes-attachments.cpp" line="+60"/>
        <source>The attachment folder must not be a symbolic link.</source>
        <translation>添付ファイルフォルダーをシンボリックリンクにすることはできません。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not create a writable attachment folder.</source>
        <translation>書き込み可能な添付ファイルフォルダーを作成できませんでした。</translation>
    </message>
    <message>
        <location line="+110"/>
        <source>Could not save the image.</source>
        <translation>画像を保存できませんでした。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Only files can be attached to a note.</source>
        <translation>ノートにはファイルのみ添付できます。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Image</source>
        <translation>画像</translation>
    </message>
    <message>
        <location line="+27"/>
        <location line="+2"/>
        <source>An attachment with this name already exists.</source>
        <translation>この名前の添付ファイルはすでに存在します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not copy an attachment: %1</source>
        <translation>添付ファイルをコピーできませんでした: %1</translation>
    </message>
</context>
<context>
    <name>NotesExtension</name>
    <message>
        <location filename="../src/builtins/notes/notes-extension.hpp" line="+26"/>
        <source>Notes</source>
        <translation>ノート</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Search Notes</source>
        <translation>ノートを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find notes by title or content.</source>
        <translation>タイトルや内容からノートを検索します。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Read Note</source>
        <translation>ノートを読む</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the content of a note.</source>
        <translation>ノートの内容を読み取ります。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Write Note</source>
        <translation>ノートを書く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create notes and change existing ones.</source>
        <translation>ノートを作成したり既存のノートを変更したりします。</translation>
    </message>
</context>
<context>
    <name>NotesPreferences</name>
    <message>
        <location filename="../src/services/notes/notes-preferences.hpp" line="+21"/>
        <source>Default directory</source>
        <translation>デフォルトディレクトリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save new notes as Markdown files in this directory. It is also included in search. Choose a writable directory, or leave unset to use Vicinae&apos;s notes directory.</source>
        <translation>新しいノートを Markdown ファイルとしてこのディレクトリに保存します（検索対象にも含まれます）。書き込み可能なディレクトリを選択するか、未設定のままにして Vicinae のノートディレクトリを使用してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Additional directories</source>
        <translation>追加ディレクトリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search Markdown files in these directories and their subdirectories, including read-only notes. Removing a directory from this list keeps its files.</source>
        <translation>これらのディレクトリとそのサブディレクトリ内の Markdown ファイルを検索対象にします（読み取り専用ノートを含む）。このリストから削除してもファイル自体は保持されます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font size</source>
        <translation>フォントサイズ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Text size of the note editor and preview, in points. Leave empty to use the same size as the rest of Vicinae.</source>
        <translation>ノートエディターおよびプレビューの文字サイズ（ポイント単位）です。空欄にすると Vicinae 全体と同じサイズになります。</translation>
    </message>
</context>
<context>
    <name>NotesViewHost</name>
    <message>
        <location filename="../src/builtins/notes/notes-view-host.hpp" line="+49"/>
        <source>Search notes…</source>
        <translation>ノートを検索…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No notes found</source>
        <translation>ノートが見つかりません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create a note to start writing.</source>
        <translation>ノートを作成して書き始めましょう。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Untitled Note</source>
        <translation>名称未設定のノート</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open Note</source>
        <translation>ノートを開く</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Delete Note</source>
        <translation>ノートを削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Delete “%1”?</source>
        <translation>「%1」を削除しますか？</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>This note will be permanently deleted.</source>
        <translation>このノートは完全に削除されます。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tags</source>
        <translation>タグ</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Create Note</source>
        <translation>ノートを作成</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Could not load notes. %1</source>
        <translation>ノートを読み込めませんでした。%1</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>All Notes</source>
        <translation>すべてのノート</translation>
    </message>
</context>
<context>
    <name>NotesWindow</name>
    <message>
        <location filename="../src/ui/qml/notes/NotesWindow.qml" line="+34"/>
        <location line="+41"/>
        <source>Untitled Note</source>
        <translation>名称未設定のノート</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Note title</source>
        <translation>ノートのタイトル</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Find in Note</source>
        <translation>ノート内を検索</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+5"/>
        <source>Create Note</source>
        <translation>ノートを作成</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Edit note</source>
        <translation>ノートを編集</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Side by side</source>
        <translation>並べて表示</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Preview note</source>
        <translation>ノートをプレビュー</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Note Actions</source>
        <translation>ノートのアクション</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search Notes…</source>
        <translation>ノートを検索…</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keep on Top</source>
        <translation>常に手前に表示</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+48"/>
        <source>Save a Copy</source>
        <translation>コピーを保存</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Delete Note…</source>
        <translation>ノートを削除…</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Reload…</source>
        <translation>再読み込み…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Undo</source>
        <translation>元に戻す</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Redo</source>
        <translation>やり直す</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cut</source>
        <translation>切り取り</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Paste</source>
        <translation>貼り付け</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Select All</source>
        <translation>すべて選択</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Find in note…</source>
        <translation>メモ内を検索…</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Previous match</source>
        <translation>前の一致</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Next match</source>
        <translation>次の一致</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close find</source>
        <translation>検索を閉じる</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Reload Note?</source>
        <translation>メモを再読み込みしますか？</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Delete Note?</source>
        <translation>メモを削除しますか？</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Discard your unsaved changes and reload the file?</source>
        <translation>未保存の変更を破棄してファイルを再読み込みしますか？</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>This note will be permanently deleted.</source>
        <translation>このメモは完全に削除されます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Cancel</source>
        <translation>キャンセル</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reload</source>
        <translation>再読み込み</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Delete</source>
        <translation>削除</translation>
    </message>
</context>
<context>
    <name>NotesWindowController</name>
    <message>
        <location filename="../src/ui/windows/notes-window-controller.cpp" line="+166"/>
        <source>Could not open this note. Close this window and try again.</source>
        <translation>このメモを開けませんでした。このウィンドウを閉じて、もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>Could not save this note. %1</source>
        <translation>このメモを保存できませんでした。%1</translation>
    </message>
    <message>
        <location line="+63"/>
        <location line="+5"/>
        <source>Could not add the attachment. %1</source>
        <translation>添付ファイルを追加できませんでした。%1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The selected text changed while adding the attachment. Try adding it again.</source>
        <translation>添付ファイルの追加中に選択テキストが変更されました。もう一度追加してみてください。</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Opening…</source>
        <translation>開いています…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Adding attachment…</source>
        <translation>添付ファイルを追加しています…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read-only</source>
        <translation>読み取り専用</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>The file is unavailable. Save a copy to keep this note.</source>
        <translation>ファイルが利用できません。このメモを保持するにはコピーを保存してください。</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Could not reload this note. Your changes are still here.</source>
        <translation>このメモを再読み込みできませんでした。変更内容は保持されています。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Could not save a copy. %1</source>
        <translation>コピーを保存できませんでした。%1</translation>
    </message>
    <message>
        <location line="+83"/>
        <source>Could not delete this note. Try again.</source>
        <translation>このメモを削除できませんでした。もう一度お試しください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not delete note.</source>
        <translation>メモを削除できませんでした。</translation>
    </message>
</context>
<context>
    <name>NotesWindowManager</name>
    <message>
        <location line="+47"/>
        <source>Could not delete note.</source>
        <translation>メモを削除できませんでした。</translation>
    </message>
</context>
<context>
    <name>NowPlayingCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+46"/>
        <source>Now Playing</source>
        <translation>再生中</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Browse and control running media players</source>
        <translation>起動中のメディアプレーヤーを表示して操作</translation>
    </message>
</context>
<context>
    <name>NowPlayingViewHost</name>
    <message>
        <location filename="../src/builtins/media/now-playing-view-host.hpp" line="+27"/>
        <source>Search players...</source>
        <translation>プレーヤーを検索…</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Players</source>
        <translation>プレーヤー</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Playing</source>
        <translation>再生中</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paused</source>
        <translation>一時停止中</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Pause</source>
        <translation>一時停止</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Play</source>
        <translation>再生</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Next Track</source>
        <translation>次のトラック</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Previous Track</source>
        <translation>前のトラック</translation>
    </message>
</context>
<context>
    <name>NullUpdateInstaller</name>
    <message>
        <location filename="../src/services/update/null-update-installer.hpp" line="+14"/>
        <source>Self update is not supported on this platform</source>
        <translation>このプラットフォームでは自動アップデートに対応していません</translation>
    </message>
</context>
<context>
    <name>OAuthOverlayView</name>
    <message>
        <location filename="../src/ui/qml/views/OAuthOverlayView.qml" line="+29"/>
        <source>Back</source>
        <translation>戻る</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>Continue with %1</source>
        <translation>%1 で続行</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>You&apos;re in!</source>
        <translation>接続完了</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Successfully connected to %1.
Back to command in an instant...</source>
        <translation>%1 に接続しました。
まもなくコマンドに戻ります…</translation>
    </message>
</context>
<context>
    <name>OAuthTokenStoreCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-33"/>
        <source>Manage OAuth Token Sets</source>
        <translation>OAuth トークンセットを管理</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Manage OAuth token sets that have been saved by extensions providing OAuth integrations.</source>
        <translation>OAuth 連携を提供する拡張機能によって保存された OAuth トークンセットを管理します。</translation>
    </message>
</context>
<context>
    <name>OAuthTokenStoreSection</name>
    <message>
        <location filename="../src/builtins/vicinae/oauth-token-store-model.hpp" line="+17"/>
        <source>OAuth Token Sets ({count})</source>
        <translation>OAuth トークンセット ({count})</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/oauth-token-store-model.cpp" line="+21"/>
        <source>Expired</source>
        <translation>期限切れ</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Remove token set</source>
        <translation>トークンセットを削除</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Are you sure?</source>
        <translation>本当に削除しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You will need to go through the OAuth login flow again the next time you want to use this service</source>
        <translation>次回このサービスを利用する際、もう一度 OAuth ログインを行う必要があります</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to remove token set</source>
        <translation>トークンセットを削除できませんでした</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Token set removed</source>
        <translation>トークンセットを削除しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Access Token</source>
        <translation>アクセストークンをコピー</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Refresh Token</source>
        <translation>リフレッシュトークンをコピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy ID Token</source>
        <translation>ID トークンをコピー</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Scopes</source>
        <translation>スコープをコピー</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Expiration Date</source>
        <translation>有効期限をコピー</translation>
    </message>
</context>
<context>
    <name>OAuthTokenStoreViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/oauth-token-store-view-host.cpp" line="+12"/>
        <source>Search token sets...</source>
        <translation>トークンセットを検索…</translation>
    </message>
</context>
<context>
    <name>OllamaFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-52"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your OpenAI API key. You can create one in the OpenAI platform dashboard.</source>
        <translation>OpenAI API キーです。OpenAI プラットフォームのダッシュボードで作成できます。</translation>
    </message>
</context>
<context>
    <name>OnboardingWindow</name>
    <message>
        <location filename="../src/ui/qml/onboarding/OnboardingWindow.qml" line="+41"/>
        <source>Grant Access</source>
        <translation>アクセスを許可</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Granted</source>
        <translation>許可済み</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+40"/>
        <source>Welcome to Vicinae</source>
        <translation>Vicinae へようこそ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Let&apos;s set it up. It only takes a minute.</source>
        <translation>初期設定を行いましょう。1分ほどで完了します。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Permissions</source>
        <translation>権限</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Vicinae needs additional permissions in order to make the best of your Mac.</source>
        <translation>Vicinae が Mac で最大限の力を発揮するには、追加の権限が必要です。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Accessibility</source>
        <translation>アクセシビリティ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Used to paste, expand snippets, and move windows.</source>
        <translation>ペースト、スニペット展開、ウィンドウ移動に使用します。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Full Disk Access</source>
        <translation>フルディスクアクセス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Allows file search to cover your entire disk.</source>
        <translation>ディスク全体を対象にファイルを検索できるようにします。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Notifications</source>
        <translation>通知</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Allows extensions to send desktop notifications.</source>
        <translation>拡張機能がデスクトップ通知を送信できるようにします。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Without accessibility access, paste, snippet expansion, and window management are unavailable.</source>
        <translation>アクセシビリティ権限がない場合、ペースト、スニペット展開、ウィンドウ操作は利用できません。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Full disk access needs to be explicitly enabled if you want file search to cover all your files.</source>
        <translation>すべてのファイルを検索対象にするには、フルディスクアクセスを明示的に有効にする必要があります。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Make it your own</source>
        <translation>自分好みにカスタマイズ</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>You will be able to change these settings later.</source>
        <translation>これらの設定は後から変更できます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Theme</source>
        <translation>テーマ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shared across the entire app.</source>
        <translation>アプリ全体に適用されます。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Global hotkey</source>
        <translation>グローバルホットキー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens the launcher from anywhere.</source>
        <translation>どこからでもランチャーを開きます。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Bind a key to &quot;vicinae toggle&quot;</source>
        <translation>キーに &quot;vicinae toggle&quot; を割り当ててください</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Open Docs</source>
        <translation>ドキュメントを開く</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Launch at login</source>
        <translation>ログイン時に起動</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starts Vicinae in the background at login.</source>
        <translation>ログイン時に Vicinae をバックグラウンドで起動します。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Setup complete</source>
        <translation>セットアップ完了</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Vicinae is running. Open the launcher with:</source>
        <translation>Vicinae が起動しました。次のキーでランチャーを開けます：</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Vicinae is running. Bind a key to &quot;vicinae toggle&quot; to open it from anywhere.</source>
        <translation>Vicinae が起動しました。どこからでも開けるよう、キーに &quot;vicinae toggle&quot; を割り当ててください。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Vicinae is open source software.</source>
        <translation>Vicinae はオープンソースソフトウェアです。</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Sponsor</source>
        <translation>スポンサーになる</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Back</source>
        <translation>戻る</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Finish</source>
        <translation>完了</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue</source>
        <translation>続ける</translation>
    </message>
</context>
<context>
    <name>OpenAICompatibleFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+68"/>
        <source>Command</source>
        <translation>コマンド</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Command that starts the agent in ACP mode. Leave empty to find it automatically.</source>
        <translation>ACP モードでエージェントを起動するコマンド。空欄にすると自動で検索します。</translation>
    </message>
</context>
<context>
    <name>OpenAIFields</name>
    <message>
        <location line="-60"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your Groq API key. You can create one in the Groq console.</source>
        <translation>Groq API キーです。Groq コンソールで作成できます。</translation>
    </message>
</context>
<context>
    <name>OpenAppAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="-56"/>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="-89"/>
        <source>Failed to start app</source>
        <translation>アプリを起動できませんでした</translation>
    </message>
</context>
<context>
    <name>OpenAppLocationAction</name>
    <message>
        <location line="-36"/>
        <source>Open Location</source>
        <translation>場所を開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to open app location</source>
        <translation>アプリの保存場所を開けませんでした</translation>
    </message>
</context>
<context>
    <name>OpenBuiltinCommandAction</name>
    <message>
        <location filename="../src/actions/command-actions.hpp" line="+17"/>
        <source>Open command</source>
        <translation>コマンドを開く</translation>
    </message>
</context>
<context>
    <name>OpenCalculatorHistoryAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+9"/>
        <source>Open Calculator History</source>
        <translation>電卓履歴を開く</translation>
    </message>
</context>
<context>
    <name>OpenClipboardSelectionAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="-5"/>
        <source>Failed to read clipboard data</source>
        <translation>クリップボードデータを読み取れませんでした</translation>
    </message>
</context>
<context>
    <name>OpenCompletedShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-32"/>
        <source>Open shortcut</source>
        <translation>ショートカットを開く</translation>
    </message>
</context>
<context>
    <name>OpenCompletedShortcutWithAction</name>
    <message>
        <location line="+114"/>
        <source>Open with...</source>
        <translation>このアプリケーションで開く…</translation>
    </message>
</context>
<context>
    <name>OpenControlPanelItemAction</name>
    <message>
        <location filename="../src/root-search/control-panel/control-panel-root-provider.cpp" line="+45"/>
        <source>Failed to open settings</source>
        <translation>設定を開けませんでした</translation>
    </message>
</context>
<context>
    <name>OpenControlPanelTaskAction</name>
    <message>
        <location line="+26"/>
        <source>Failed to open settings</source>
        <translation>設定を開けませんでした</translation>
    </message>
</context>
<context>
    <name>OpenDefaultVicinaeConfig</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-117"/>
        <source>Open Default Config File</source>
        <translation>デフォルト設定ファイルを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the default vicinae configuration file</source>
        <translation>デフォルトの Vicinae 設定ファイルを開きます</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Failed to open temporary file</source>
        <translation>一時ファイルを開けませんでした</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to open default config file</source>
        <translation>デフォルト設定ファイルを開けませんでした</translation>
    </message>
</context>
<context>
    <name>OpenDiscordCommand</name>
    <message>
        <location line="-85"/>
        <source>Join the Discord Server</source>
        <translation>Discord サーバーに参加</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open link to join the official Vicinae discord server.</source>
        <translation>公式 Vicinae Discord サーバーへの参加リンクを開きます。</translation>
    </message>
</context>
<context>
    <name>OpenFileAction</name>
    <message>
        <location filename="../src/actions/file-actions.hpp" line="+18"/>
        <source>Open with %1</source>
        <translation>%1 で開く</translation>
    </message>
</context>
<context>
    <name>OpenInBrowserAction</name>
    <message>
        <location filename="../src/actions/app-actions.hpp" line="+117"/>
        <source>Open in browser</source>
        <translation>ブラウザーで開く</translation>
    </message>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+160"/>
        <source>Failed to open in browser</source>
        <translation>ブラウザーで開けませんでした</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Opened in browser</source>
        <translation>ブラウザーで開きました</translation>
    </message>
</context>
<context>
    <name>OpenInTerminalAction</name>
    <message>
        <location filename="../src/actions/app-actions.hpp" line="-74"/>
        <source>Open in %1</source>
        <translation>%1 で開く</translation>
    </message>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="-150"/>
        <source>Failed to start app</source>
        <translation>アプリを起動できませんでした</translation>
    </message>
</context>
<context>
    <name>OpenItemPreferencesAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="-28"/>
        <source>Open Preferences</source>
        <translation>設定を開く</translation>
    </message>
</context>
<context>
    <name>OpenLastChatCommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-29"/>
        <source>Open Last AI Chat</source>
        <translation>前回の AI チャットを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick up your most recent AI conversation.</source>
        <translation>直近の AI との会話を続けます。</translation>
    </message>
</context>
<context>
    <name>OpenRawProgramAction</name>
    <message>
        <location filename="../src/actions/app-actions.hpp" line="+25"/>
        <source>Execute program</source>
        <translation>プログラムを実行</translation>
    </message>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+35"/>
        <source>Failed to start app</source>
        <translation>アプリを起動できませんでした</translation>
    </message>
</context>
<context>
    <name>OpenRouterFields</name>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+19"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your Mistral AI API key. You can find it in your Mistral dashboard.</source>
        <translation>Mistral AI API キーです。Mistral ダッシュボードで確認できます。</translation>
    </message>
</context>
<context>
    <name>OpenSettingsCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+100"/>
        <source>Open Vicinae Settings</source>
        <translation>Vicinae 設定を開く</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the vicinae settings window, which is an independent floating window.</source>
        <translation>独立したフローティングウィンドウとして Vicinae の設定画面を開きます。</translation>
    </message>
</context>
<context>
    <name>OpenSettingsPaneAction</name>
    <message>
        <location filename="../src/root-search/macos-settings/macos-settings-root-provider.mm" line="-143"/>
        <source>Failed to open System Settings</source>
        <translation>システム設定を開けませんでした</translation>
    </message>
</context>
<context>
    <name>OpenShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="-161"/>
        <source>No default app to open %1</source>
        <translation>%1 を開くデフォルトアプリがありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No app with id %1</source>
        <translation>ID %1 のアプリが見つかりません</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+7"/>
        <source>Open shortcut</source>
        <translation>ショートカットを開く</translation>
    </message>
</context>
<context>
    <name>OpenShortcutFromSearchText</name>
    <message>
        <location line="+43"/>
        <source>Open shortcut</source>
        <translation>ショートカットを開く</translation>
    </message>
</context>
<context>
    <name>OpenVicinaeConfig</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-76"/>
        <source>Open Config File</source>
        <translation>設定ファイルを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the main vicinae configuration file</source>
        <translation>Vicinae のメイン設定ファイルを開きます</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Show Log File</source>
        <translation>ログファイルを表示</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the Vicinae log file in your file browser</source>
        <translation>Vicinae のログファイルをファイラーで開きます</translation>
    </message>
</context>
<context>
    <name>OpenWindowsSettingAction</name>
    <message>
        <location filename="../src/root-search/windows-settings/windows-settings-root-provider.cpp" line="+147"/>
        <source>Failed to open settings</source>
        <translation>設定を開けませんでした</translation>
    </message>
</context>
<context>
    <name>OpenWithAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+119"/>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+36"/>
        <source>Open with...</source>
        <translation>このアプリケーションで開く…</translation>
    </message>
</context>
<context>
    <name>PasteLastScreenshotCommand</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-extension.hpp" line="+30"/>
        <source>Paste Last Screenshot</source>
        <translation>最新のスクリーンショットをペースト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Paste the most recent saved screenshot into the active app.</source>
        <translation>最後に保存されたスクリーンショットをアクティブなアプリにペーストします。</translation>
    </message>
</context>
<context>
    <name>PasteToFocusedWindowAction</name>
    <message>
        <location filename="../src/actions/clipboard-actions.hpp" line="+16"/>
        <source>Paste to %1</source>
        <translation>%1 にペースト</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Paste to active window</source>
        <translation>アクティブなウィンドウにペースト</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Copy to focused window</source>
        <translation>フォーカス中のウィンドウにコピー</translation>
    </message>
</context>
<context>
    <name>PinCalculatorHistoryRecordAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+28"/>
        <source>Entry pinned</source>
        <translation>履歴をピン留めしました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pin entry</source>
        <translation>履歴をピン留め</translation>
    </message>
</context>
<context>
    <name>PinClipboardAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+31"/>
        <source>Selection pinned</source>
        <translation>選択項目をピン留めしました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Selection unpinned</source>
        <translation>選択項目のピン留めを解除しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to change pin status</source>
        <translation>ピン留め状態を変更できませんでした</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Pin</source>
        <translation>ピン留め</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Unpin</source>
        <translation>ピン留めを解除</translation>
    </message>
</context>
<context>
    <name>PinEmojiAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="-345"/>
        <source>Pin emoji</source>
        <translation>絵文字をピン留め</translation>
    </message>
</context>
<context>
    <name>PinWindowAction</name>
    <message>
        <location filename="../src/actions/window-actions.hpp" line="+37"/>
        <source>Unpin from all workspaces</source>
        <translation>全ワークスペースへのピン留めを解除</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Pin to all workspaces</source>
        <translation>全ワークスペースにピン留め</translation>
    </message>
</context>
<context>
    <name>PlayPauseCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="-100"/>
        <source>Play / Pause</source>
        <translation>再生 / 一時停止</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle playback of the active media player</source>
        <translation>アクティブなメディアプレーヤーの再生・一時停止を切り替え</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>player</source>
        <translation>プレーヤー</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to toggle playback</source>
        <translation>再生・一時停止を切り替えられませんでした</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Paused</source>
        <translation>一時停止中</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Playing %1</source>
        <translation>%1 を再生中</translation>
    </message>
</context>
<context>
    <name>PowerCommandPreferences</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-285"/>
        <source>Ask for confirmation</source>
        <translation>実行前に確認</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Custom program</source>
        <translation>カスタムプログラム</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom shell command to run instead of the default implementation</source>
        <translation>デフォルトの処理の代わりに実行するカスタムシェルコマンド</translation>
    </message>
</context>
<context>
    <name>PowerManagementCommand</name>
    <message>
        <location line="+33"/>
        <source>Failed to execute custom program %1</source>
        <translation>カスタムプログラム %1 を実行できませんでした</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Are you sure</source>
        <translation>よろしいですか？</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>High-impact operation, please confirm</source>
        <translation>影響の大きい操作です。実行を確認してください</translation>
    </message>
</context>
<context>
    <name>PowerManagementExtension</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.hpp" line="+8"/>
        <source>Power Management</source>
        <translation>電源管理</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Power off, suspend, sleep, hibernate your computer.</source>
        <translation>コンピューターの電源オフ、サスペンド、スリープ、休止状態を実行します。</translation>
    </message>
</context>
<context>
    <name>PowerOffCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+137"/>
        <source>Power Off System</source>
        <translation>システムを電源オフ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Power off the system</source>
        <translation>システムの電源をオフにします</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>System cannot power off</source>
        <translation>システムの電源をオフにできません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to power off</source>
        <translation>電源オフに失敗しました</translation>
    </message>
</context>
<context>
    <name>PreferenceSchema</name>
    <message>
        <location filename="../src/services/app-service/app-preferences.hpp" line="-36"/>
        <source>Default action</source>
        <translation>デフォルトアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Action to perform when the return key is pressed. Always default to &apos;launch&apos; if the app has no open window.</source>
        <translation>Return キーを押したときのデフォルト動作。開いているウィンドウがない場合は常に「起動」になります。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Focus window</source>
        <translation>ウィンドウにフォーカス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Launch app</source>
        <translation>アプリを起動</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Launch Prefix</source>
        <translation>起動プレフィックス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom app launcher to use. Affects applications as well as their sub-actions.</source>
        <translation>使用するカスタムアプリランチャー。アプリケーションとサブアクションの両方に適用されます。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+9"/>
        <location line="+6"/>
        <source>Application directories</source>
        <translation>アプリケーションディレクトリ</translation>
    </message>
    <message>
        <location line="-14"/>
        <source>Directories applications are sourced from. The list cannot be modified directly. In order to do so, you need to append additonal paths to the &lt;b&gt;XDG_DATA_DIRS&lt;/b&gt; environment variables.</source>
        <translation>アプリケーションの検索元ディレクトリです。このリストは直接変更できません。変更するには、環境変数 &lt;b&gt;XDG_DATA_DIRS&lt;/b&gt; にパスを追加してください。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Directories applications are sourced from.</source>
        <translation>アプリケーションの検索元ディレクトリです。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Directories applications are sourced from. System directories are always scanned and cannot be removed.</source>
        <translation>アプリケーションの検索元ディレクトリです。システムディレクトリは常にスキャンされ、削除できません。</translation>
    </message>
    <message>
        <location filename="../src/services/notes/notes-preferences.hpp" line="-15"/>
        <source>Default directory</source>
        <translation>デフォルトディレクトリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save new notes as Markdown files in this directory. It is also included in search. Choose a writable directory, or leave unset to use Vicinae&apos;s notes directory.</source>
        <translation>新しいメモをこのディレクトリに Markdown ファイルとして保存します。検索対象にも含まれます。書き込み可能なディレクトリを選択するか、空欄のままにして Vicinae のメモ用ディレクトリを使用してください。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Additional directories</source>
        <translation>追加ディレクトリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search Markdown files in these directories and their subdirectories, including read-only notes. Removing a directory from this list keeps its files.</source>
        <translation>これらのディレクトリとサブディレクトリ内の Markdown ファイルを検索します（読み取り専用のメモを含む）。リストから削除してもファイル自体は残ります。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font size</source>
        <translation>フォントサイズ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Text size of the note editor and preview, in points. Leave empty to use the same size as the rest of Vicinae.</source>
        <translation>メモのエディターとプレビューの文字サイズ（ポイント単位）。空欄にすると Vicinae 本体のサイズと同じになります。</translation>
    </message>
    <message>
        <location filename="../src/builtins/clipboard/clipboard-preferences.hpp" line="-52"/>
        <source>Clipboard monitoring</source>
        <translation>クリップボードの監視</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Whether new clipboard selections are appended to the history</source>
        <translation>新しいクリップボードのコピー内容を履歴に追加するかどうか</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Ignore Passwords</source>
        <translation>パスワードを無視</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ignore selections that can be identified as a password. May not work with all apps.</source>
        <translation>パスワードと識別されたコピー内容を履歴から除外します。すべてのアプリで機能するとは限りません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Preserve tagged</source>
        <translation>タグ付きを保持</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Never evict or mass delete selections that have been explicitly tagged (pinned, custom keyword)</source>
        <translation>明示的にタグ付けされた項目（ピン留め、カスタムキーワード）を自動削除や一括削除の対象外にします</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Excluded apps</source>
        <translation>除外アプリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Never add selections copied from these apps to the history</source>
        <translation>これらのアプリからコピーした内容を履歴に追加しません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Eviction threshold</source>
        <translation>自動削除の期限</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Automatically delete selections older than this threshold</source>
        <translation>この期間より古い履歴を自動的に削除します</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Never</source>
        <translation>削除しない</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="+126"/>
        <source>15 minutes</source>
        <translation>15 分</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 hour</source>
        <translation>1 時間</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 day</source>
        <translation>1 日</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 week</source>
        <translation>1 週間</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 month</source>
        <translation>1 か月</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 year</source>
        <translation>1 年</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Erase on startup</source>
        <translation>起動時に消去</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Erase clipboard history every time the vicinae server is started</source>
        <translation>Vicinae サーバーの起動時に毎回クリップボード履歴を消去します</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Image tagging model</source>
        <translation>画像タグ付けモデル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model used to automatically title and tag copied images</source>
        <translation>コピーした画像に自動でタイトルとタグを付けるために使用するモデル</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/builtins/dictation/dictation-preferences.hpp" line="+38"/>
        <source>None</source>
        <translation>なし</translation>
    </message>
    <message>
        <location line="+17"/>
        <location filename="../src/builtins/system/system-run-model.hpp" line="-20"/>
        <location filename="../src/builtins/vicinae/emoji-preferences.hpp" line="-15"/>
        <source>Default Action</source>
        <translation>デフォルトアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/builtins/vicinae/emoji-preferences.hpp" line="+1"/>
        <source>The default action to perform on pressing return. Paste is only available if your environment supports it.</source>
        <translation>Return キーを押したときのデフォルト動作。ペーストはお使いの環境が対応している場合のみ利用できます。</translation>
    </message>
    <message>
        <location line="+7"/>
        <location filename="../src/builtins/vicinae/emoji-preferences.hpp" line="+6"/>
        <source>Paste</source>
        <translation>ペースト</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/builtins/vicinae/emoji-preferences.hpp" line="+2"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-200"/>
        <source>Ask for confirmation</source>
        <translation>実行前に確認</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Custom program</source>
        <translation>カスタムプログラム</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom shell command to run instead of the default implementation</source>
        <translation>デフォルトの処理の代わりに実行するカスタムシェルコマンド</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/browse-apps-preferences.hpp" line="-1"/>
        <source>Sort alphabetically</source>
        <translation>アルファベット順に並べ替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show hidden apps</source>
        <translation>非表示アプリを表示</translation>
    </message>
    <message>
        <location filename="../src/builtins/dictation/dictation-preferences.hpp" line="-12"/>
        <source>Transcription model</source>
        <translation>文字起こしモデル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Model used to turn your voice into text. You can configure cloud options, or Vicinae can download and run local transcription models for you.</source>
        <translation>音声をテキストに変換するモデル。クラウドオプションを設定するか、Vicinae でローカルの文字起こしモデルをダウンロードして実行できます。</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Language</source>
        <translation>言語</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Language you dictate in. Some models can auto-detect it, others need it set explicitly.</source>
        <translation>音声入力で使用する言語。自動検出に対応したモデルと、明示的な指定が必要なモデルがあります。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Auto-detect</source>
        <translation>自動検出</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>All languages</source>
        <translation>すべての言語</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Sound Effects</source>
        <translation>効果音</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Whether to play a sound effect when starting or stopping dictation.</source>
        <translation>音声入力の開始時・停止時に効果音を再生するかどうか。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pause media</source>
        <translation>メディアを一時停止</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pause media players when recording and resume them after. The audio output is muted instead when players cannot be controlled.</source>
        <translation>録音中はメディアプレーヤーを一時停止し、終了後に再開します。プレーヤーを制御できない場合はオーディオ出力をミュートします。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Dictation Action</source>
        <translation>音声入力後のアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What to do after dictation</source>
        <translation>音声入力の完了後に実行する操作</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Paste to active window</source>
        <translation>アクティブなウィンドウにペースト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to clipboard</source>
        <translation>クリップボードにコピー</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/system-run-model.hpp" line="+1"/>
        <source>The default action to run on pressing return</source>
        <translation>Return キーを押したときのデフォルト動作</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run in terminal</source>
        <translation>ターミナルで実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run in terminal (hold)</source>
        <translation>ターミナルで実行（終了後に維持）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run directly</source>
        <translation>直接実行</translation>
    </message>
    <message>
        <location filename="../src/services/ai/ai-preferences.hpp" line="+52"/>
        <source>Providers</source>
        <translation>プロバイダー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Local and cloud AI providers. Their models power dictation and Quick AI.</source>
        <translation>ローカルおよびクラウドの AI プロバイダー。文字起こしや Quick AI で使用されます。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Default model</source>
        <translation>デフォルトモデル</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The model new conversations start with in AI Chat and Quick AI, also used by extensions that don&apos;t ask for a specific one.</source>
        <translation>AI Chat や Quick AI で新しい会話を始める際に使うモデル。特定のモデルを指定しない拡張機能でも使用されます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Custom instructions</source>
        <translation>カスタム指示</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tell the AI how to respond in Quick AI and AI Chat: your language, tone, how long answers should be, or anything it should know about you.</source>
        <translation>Quick AI や AI Chat での応答方法を指定します（言語、口調、回答の長さ、前提知識など）。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Answer in French. Keep answers short unless I ask for details.</source>
        <translation>フランス語で回答してください。詳細を求めない限り、回答は短めにしてください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enable tools</source>
        <translation>ツールを有効にする</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Allow AI models to use tools from enabled extensions.</source>
        <translation>有効な拡張機能のツールを AI モデルが使用できるようにします。</translation>
    </message>
    <message>
        <location filename="../src/services/ai/ai-provider-types.hpp" line="-171"/>
        <location line="+54"/>
        <location line="+38"/>
        <location line="+14"/>
        <location line="+21"/>
        <location line="+21"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="-147"/>
        <source>How this instance is shown in model lists.</source>
        <translation>モデル一覧でのこのインスタンスの表示名。</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+54"/>
        <location line="+52"/>
        <location line="+21"/>
        <location line="+21"/>
        <source>Server URL</source>
        <translation>サーバー URL</translation>
    </message>
    <message>
        <location line="-147"/>
        <source>The address of your Ollama instance.</source>
        <translation>Ollama インスタンスのアドレス。</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+10"/>
        <location line="+10"/>
        <location line="+10"/>
        <location line="+21"/>
        <location line="+51"/>
        <location line="+21"/>
        <source>API Key</source>
        <translation>API キー</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>Your OpenAI API key. You can create one in the OpenAI platform dashboard.</source>
        <translation>OpenAI API キーです。OpenAI プラットフォームのダッシュボードで作成できます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Your Groq API key. You can create one in the Groq console.</source>
        <translation>Groq API キーです。Groq コンソールで作成できます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Your OpenRouter API key. You can create one in your OpenRouter settings.</source>
        <translation>OpenRouter API キーです。OpenRouter の設定で作成できます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Your Mistral AI API key. You can find it in your Mistral dashboard.</source>
        <translation>Mistral AI API キーです。Mistral ダッシュボードで確認できます。</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+52"/>
        <location line="+21"/>
        <location line="+21"/>
        <source>How this server is shown in model lists.</source>
        <translation>モデル一覧でのこのサーバーの表示名。</translation>
    </message>
    <message>
        <location line="-88"/>
        <source>Base URL of the OpenAI-compatible API, including the version prefix if the server has one.</source>
        <translation>OpenAI 互換 API のベース URL。バージョンプレフィックスがある場合はそれも含めて指定します。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Leave empty if the server does not require one.</source>
        <translation>サーバーで不要な場合は空欄のままにしてください。</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+14"/>
        <source>Command</source>
        <translation>コマンド</translation>
    </message>
    <message>
        <location line="-13"/>
        <source>Command that starts the agent in ACP mode. Leave empty to find it automatically.</source>
        <translation>ACP モードでエージェントを起動するコマンド。空欄にすると自動で検索します。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>How this agent is shown in model lists.</source>
        <translation>モデル一覧でのこのエージェントの表示名。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Command that starts the agent in ACP mode, with its arguments.</source>
        <translation>ACP モードでエージェントを起動するコマンドと引数。</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>The address of your llama-server instance.</source>
        <translation>llama-server インスタンスのアドレス。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Only needed if the llama-server was started with an API key.</source>
        <translation>llama-server を API キー付きで起動した場合のみ必要です。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>The address of your Lemonade server.</source>
        <translation>Lemonade サーバーのアドレス。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Only needed if the server was started with an API key.</source>
        <translation>サーバーを API キー付きで起動した場合のみ必要です。</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>The address of your audio.cpp server.</source>
        <translation>audio.cpp サーバーのアドレス。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keep models loaded</source>
        <translation>モデルをメモリに保持</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How long a model stays in memory after its last use.</source>
        <translation>最後の使用後にモデルをメモリ内に保持する時間。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unload immediately</source>
        <translation>すぐにアンロード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>1 minute</source>
        <translation>1 分</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>5 minutes</source>
        <translation>5 分</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Until Vicinae quits</source>
        <translation>Vicinae の終了まで</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Run models on</source>
        <translation>モデルの実行先</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Falls back to the CPU when no compatible GPU is available.</source>
        <translation>対応する GPU がない場合は CPU にフォールバックします。</translation>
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
    <message>
        <location filename="../src/builtins/vicinae/emoji-preferences.hpp" line="+5"/>
        <source>Skin tone</source>
        <translation>肌のトーン</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skin tone to use for relevant emojis.</source>
        <translation>対応する絵文字に使用する肌の色。</translation>
    </message>
    <message>
        <location filename="../src/builtins/snippet/snippet-extension.hpp" line="+25"/>
        <source>Expansion</source>
        <translation>展開</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Enable automatic snippet expansion when triggers are typed</source>
        <translation>トリガー入力時にスニペットを自動展開する</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Undo</source>
        <translation>元に戻す</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Press backspace immediately after expansion to undo and restore the trigger text</source>
        <translation>展開直後に Backspace キーを押して取り消し、元のトリガー文字列に戻す</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keyboard layout</source>
        <translation>キーボードレイアウト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>XKB layout used for trigger detection (e.g. &quot;us&quot;, &quot;fr&quot;). Leave empty for system default.</source>
        <translation>トリガー検出に使用する XKB レイアウト（例: &quot;us&quot;、&quot;fr&quot;）。空欄でシステムデフォルトを使用します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pre-paste delay (ms)</source>
        <translation>ペースト前の遅延 (ms)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delay between setting clipboard and injecting paste shortcut. Increase if expansions paste empty on slow compositors.</source>
        <translation>クリップボード設定からペーストショートカット送信までの待機時間。低速なコンポジタで空のままペーストされる場合は増やしてください。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Key injection delay (ms)</source>
        <translation>キー入力の遅延 (ms)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delay between injected key events. Increase if expansions produce missing or garbled characters on slow compositors.</source>
        <translation>送信するキーイベント間の待機時間。低速なコンポジタで文字抜けや文字化けが起きる場合は増やしてください。</translation>
    </message>
</context>
<context>
    <name>PreviewFontAction</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="-123"/>
        <source>Preview font</source>
        <translation>フォントをプレビュー</translation>
    </message>
</context>
<context>
    <name>PreviousTrackCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+43"/>
        <location line="+26"/>
        <source>Previous Track</source>
        <translation>前のトラック</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Skip to the previous track</source>
        <translation>前のトラックにスキップ</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>player</source>
        <translation>プレーヤー</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>%1 cannot skip to the previous track</source>
        <translation>%1 は前のトラックにスキップできません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to skip to the previous track</source>
        <translation>前のトラックにスキップできませんでした</translation>
    </message>
</context>
<context>
    <name>ProgramsSection</name>
    <message>
        <location filename="../src/builtins/system/system-run-model.hpp" line="+34"/>
        <source>Programs (%1)</source>
        <translation>プログラム (%1)</translation>
    </message>
    <message>
        <location filename="../src/builtins/system/system-run-model.cpp" line="+52"/>
        <source>Open in %1 (hold)</source>
        <translation>%1 で開く（長押し）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open in %1</source>
        <translation>%1 で開く</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Copy exec path</source>
        <translation>実行パスをコピー</translation>
    </message>
</context>
<context>
    <name>ProviderSearchSection</name>
    <message>
        <location filename="../src/builtins/root/provider-search-model.hpp" line="+11"/>
        <source>Results ({count})</source>
        <translation>検索結果 ({count})</translation>
    </message>
</context>
<context>
    <name>ProviderSearchViewHost</name>
    <message>
        <location filename="../src/builtins/root/provider-search-view-host.cpp" line="+15"/>
        <source>Search %1</source>
        <translation>%1 を検索</translation>
    </message>
</context>
<context>
    <name>PutCalculatorAnswerInSearchBar</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="-20"/>
        <source>Put answer in search bar</source>
        <translation>計算結果を検索バーに入力</translation>
    </message>
</context>
<context>
    <name>QObject</name>
    <message>
        <location filename="../src/utils/utils.cpp" line="+48"/>
        <source>in the future</source>
        <translation>未来</translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n year(s) ago</source>
        <translation>
            <numerusform>%n 年前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n month(s) ago</source>
        <translation>
            <numerusform>%n か月前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>%n 日前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n hour(s) ago</source>
        <translation>
            <numerusform>%n 時間前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n minute(s) ago</source>
        <translation>
            <numerusform>%n 分前</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>just now</source>
        <translation>たった今</translation>
    </message>
</context>
<context>
    <name>QuickAICommand</name>
    <message>
        <location filename="../src/builtins/ai/ai-extension.hpp" line="-23"/>
        <source>Quick AI</source>
        <translation>Quick AI</translation>
    </message>
    <message>
        <location filename="../src/builtins/ai/ai-extension.cpp" line="+19"/>
        <source>Set up an AI provider</source>
        <translation>AI プロバイダーを設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Quick AI needs a language model before it can answer. Add an AI provider in the settings.</source>
        <translation>Quick AI で回答するには言語モデルが必要です。設定から AI プロバイダーを追加してください。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open AI Settings</source>
        <translation>AI 設定を開く</translation>
    </message>
</context>
<context>
    <name>QuickAIView</name>
    <message>
        <location filename="../src/ui/qml/views/QuickAIView.qml" line="+54"/>
        <source>Open in AI Chat</source>
        <translation>AI チャットで開く</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Ask anything...</source>
        <translation>何でも質問...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Ask a follow-up...</source>
        <translation>続けて質問...</translation>
    </message>
</context>
<context>
    <name>QuickAIViewHost</name>
    <message>
        <location filename="../src/builtins/ai/quick-ai-view-host.cpp" line="+82"/>
        <source>Could not load conversations.</source>
        <translation>会話を読み込めませんでした。</translation>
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
        <translation>アプリケーションを終了</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to quit %1</source>
        <translation>%1 を終了できませんでした</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Quit %1</source>
        <translation>%1 を終了</translation>
    </message>
</context>
<context>
    <name>RaycastCompatExtension</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-compat-extension.hpp" line="+15"/>
        <source>Raycast compatibility features</source>
        <translation>Raycast 互換機能</translation>
    </message>
</context>
<context>
    <name>RaycastStoreCommand</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-command.hpp" line="+15"/>
        <source>Install compatible extensions from the Raycast store</source>
        <translation>Raycast Store から互換性のある拡張機能をインストール</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>
# Welcome to the Raycast Extension Store

Vicinae provides direct integration with the official [Raycast store](https://www.raycast.com/store), allowing you to search and install Raycast extensions directly from Vicinae.
</source>
        <translation>
# Raycast Extension Store へようこそ

Vicinae は公式の [Raycast Store](https://www.raycast.com/store) と直接連携しており、Vicinae から Raycast 拡張機能を直接検索してインストールできます。
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>
Each extension has a colored compatibility indicator showing how well it works on Linux.

Vicinae also has its own [extension store](vicinae://launch/core/store), which does not suffer from these limitations.
</source>
        <translation>
各拡張機能には Linux での動作状況を示す色付きの互換性インジケーターが表示されます。

Vicinae には独自の [Extension Store](vicinae://launch/core/store) もあり、こうした制限を受けずに利用できます。
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>
Vicinae also has its own [extension store](vicinae://launch/core/store).
</source>
        <translation>
Vicinae には独自の [Extension Store](vicinae://launch/core/store) もあります。
</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Continue to store</source>
        <translation>ストアへ進む</translation>
    </message>
</context>
<context>
    <name>RaycastStoreDetailHost</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-detail-host.cpp" line="+41"/>
        <source>Failed to load extension</source>
        <translation>拡張機能の読み込みに失敗しました</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The extension &quot;%1&quot; could not be loaded. It may not exist or the store may be unreachable.</source>
        <translation>拡張機能「%1」を読み込めませんでした。存在しないか、ストアに接続できない可能性があります。</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Extension Store - %1</source>
        <translation>Extension Store - %1</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>This extension should be fully compatible.</source>
        <translation>この拡張機能は完全に互換性があります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This extension works but has a few quirks.</source>
        <translation>この拡張機能は動作しますが、一部不具合や制限があります。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This extension is not compatible.</source>
        <translation>この拡張機能には互換性がありません。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No compatibility data is available for this extension.</source>
        <translation>この拡張機能の互換性データはありません。</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>No compatibility data is available — this extension may or may not work.</source>
        <translation>互換性データがありません — この拡張機能は動作する場合としない場合があります。</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>Extension Store</source>
        <translation>Extension Store</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Report issue</source>
        <translation>問題を報告</translation>
    </message>
</context>
<context>
    <name>RaycastStoreSection</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-model.cpp" line="+46"/>
        <source>Show details</source>
        <translation>詳細を表示</translation>
    </message>
</context>
<context>
    <name>RaycastStoreViewHost</name>
    <message>
        <location filename="../src/builtins/raycast/raycast-store-view-host.cpp" line="+36"/>
        <source>Browse Raycast extensions</source>
        <translation>Raycast 拡張機能を参照</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Failed to fetch extensions</source>
        <translation>拡張機能の取得に失敗しました</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Extensions</source>
        <translation>拡張機能</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to search extensions</source>
        <translation>拡張機能の検索に失敗しました</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Results</source>
        <translation>検索結果</translation>
    </message>
</context>
<context>
    <name>RebootCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+124"/>
        <source>Reboot System</source>
        <translation>システムを再起動</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reboot the system</source>
        <translation>システムを再起動します</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>System can&apos;t reboot</source>
        <translation>システムを再起動できません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to reboot</source>
        <translation>再起動に失敗しました</translation>
    </message>
</context>
<context>
    <name>RebuildFileIndexCommand</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="-64"/>
        <source>Rebuild File Index</source>
        <translation>ファイルインデックスを再構築</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fully rebuild the file index. Running this manually can be useful if the file search feels particularly out of date.</source>
        <translation>ファイルインデックスを完全に再構築します。ファイル検索の結果が古いと感じる場合に手動で実行すると効果的です。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Are you sure?</source>
        <translation>よろしいですか？</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rebuilding the entire index can be time consuming and CPU intensive, depending on the number of files present in your home directory.</source>
        <translation>ホームディレクトリ内のファイル数によっては、インデックス全体の再構築に時間がかかり、CPU 負荷が高くなる場合があります。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset</source>
        <translation>リセット</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Index rebuild started...</source>
        <translation>インデックスの再構築を開始しました...</translation>
    </message>
</context>
<context>
    <name>RefreshAppsCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/refresh-apps-command.hpp" line="+12"/>
        <source>Refresh Apps</source>
        <translation>アプリ一覧を更新</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Force a refresh of the application database. The database should normally automatically update itself on changes, but this can help working around some edge cases.</source>
        <translation>アプリケーションデータベースを強制更新します。通常は変更時に自動更新されますが、一部の例外的なケースへの対処に役立ちます。</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/refresh-apps-command.cpp" line="+15"/>
        <source>Apps successfully refreshed</source>
        <translation>アプリ一覧を更新しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to refresh apps</source>
        <translation>アプリ一覧の更新に失敗しました</translation>
    </message>
</context>
<context>
    <name>RegisteredTool</name>
    <message>
        <location filename="../src/services/ai/tool-registry.cpp" line="+43"/>
        <source>This tool is not enabled.</source>
        <translation>このツールは有効になっていません。</translation>
    </message>
</context>
<context>
    <name>ReloadScriptDirectoriesCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+76"/>
        <source>Reload Script Directories</source>
        <translation>スクリプトディレクトリを再読み込み</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reload script directories</source>
        <translation>スクリプトディレクトリを再読み込み</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>New scan triggered, index will update shortly</source>
        <translation>再スキャンを開始しました。インデックスはまもなく更新されます</translation>
    </message>
</context>
<context>
    <name>RemoveAllCalculatorHistoryRecordsAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="+76"/>
        <source>Delete all entries</source>
        <translation>すべての項目を削除</translation>
    </message>
</context>
<context>
    <name>RemoveAllSelectionsAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="+28"/>
        <source>Are you sure?</source>
        <translation>よろしいですか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>All your clipboard history will be lost forever</source>
        <translation>クリップボード履歴がすべて完全に失われます</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete all</source>
        <translation>すべて削除</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>All selections were removed</source>
        <translation>すべての項目を削除しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove all selections</source>
        <translation>すべての項目の削除に失敗しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove all</source>
        <translation>すべて削除</translation>
    </message>
</context>
<context>
    <name>RemoveCalculatorHistoryRecordAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="-22"/>
        <source>Entry removed</source>
        <translation>項目を削除しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove entry</source>
        <translation>項目の削除に失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Delete entry</source>
        <translation>項目を削除</translation>
    </message>
</context>
<context>
    <name>RemoveSelectionAction</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-actions.hpp" line="-71"/>
        <source>Entry removed</source>
        <translation>項目を削除しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove entry</source>
        <translation>項目の削除に失敗しました</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove entry</source>
        <translation>項目を削除</translation>
    </message>
</context>
<context>
    <name>RemoveShortcutAction</name>
    <message>
        <location filename="../src/actions/shortcut-actions.hpp" line="+33"/>
        <source>Removed link</source>
        <translation>リンクを削除しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove link</source>
        <translation>リンクの削除に失敗しました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Remove link</source>
        <translation>リンクを削除</translation>
    </message>
</context>
<context>
    <name>ReportVicinaeBugCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/report-bug-command.hpp" line="+10"/>
        <source>Report a Vicinae Bug</source>
        <translation>Vicinae のバグを報告</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Navigate to Vicinae issue creation page with all relevant informations pre-filled.</source>
        <translation>関連情報が事前入力された Vicinae の Issue 作成ページを開きます。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Title</source>
        <translation>タイトル</translation>
    </message>
</context>
<context>
    <name>ResetEmojiRankingAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="+21"/>
        <source>Reset ranking</source>
        <translation>ランキングをリセット</translation>
    </message>
</context>
<context>
    <name>ResetEmojiSkinToneAction</name>
    <message>
        <location line="+34"/>
        <source>Reset to preference</source>
        <translation>環境設定に戻す</translation>
    </message>
</context>
<context>
    <name>ResetItemRanking</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="-69"/>
        <source>Ranking was successfully reset</source>
        <translation>ランキングをリセットしました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Unable to reset ranking</source>
        <translation>ランキングをリセットできませんでした</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Are you sure?</source>
        <translation>よろしいですか？</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You will have to rebuild search history for this item in order for it to reappear on top of the root search results.</source>
        <translation>この項目をルート検索結果の上位に再び表示させるには、検索履歴をやり直す必要があります。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset</source>
        <translation>リセット</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reset ranking</source>
        <translation>ランキングをリセット</translation>
    </message>
</context>
<context>
    <name>RevealFileInFolderAction</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="+31"/>
        <source>Show in file browser</source>
        <translation>ファイルブラウザーで表示</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to open folder</source>
        <translation>フォルダーを開けませんでした</translation>
    </message>
</context>
<context>
    <name>RootAiCommandItem</name>
    <message>
        <location filename="../src/root-search/ai-commands/ai-command-root-provider.cpp" line="-40"/>
        <location line="+3"/>
        <source>AI Command</source>
        <translation>AI コマンド</translation>
    </message>
</context>
<context>
    <name>RootCalculatorSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="+89"/>
        <source>Calculator</source>
        <translation>計算機</translation>
    </message>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="+175"/>
        <source>Copy unformatted answer</source>
        <translation>書式なしで結果をコピー</translation>
    </message>
</context>
<context>
    <name>RootFallbackSection</name>
    <message>
        <location line="+259"/>
        <source>Use &quot;%1&quot; with...</source>
        <translation>「%1」を別のコマンドで使用...</translation>
    </message>
</context>
<context>
    <name>RootFavoritesSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="+67"/>
        <source>Favorites</source>
        <translation>お気に入り</translation>
    </message>
</context>
<context>
    <name>RootFilesSection</name>
    <message>
        <location line="+52"/>
        <source>Files</source>
        <translation>ファイル</translation>
    </message>
</context>
<context>
    <name>RootLinkSection</name>
    <message>
        <location line="-141"/>
        <source>Link</source>
        <translation>リンク</translation>
    </message>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="-311"/>
        <source>Open in %1</source>
        <translation>%1 で開く</translation>
    </message>
</context>
<context>
    <name>RootNewsSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="+66"/>
        <source>What&apos;s New</source>
        <translation>新着情報</translation>
    </message>
</context>
<context>
    <name>RootResultsSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="+204"/>
        <source>Suggestions</source>
        <translation>候補</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Results (%1)</source>
        <translation>検索結果 (%1)</translation>
    </message>
</context>
<context>
    <name>RootSearchActionGenerator</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="+71"/>
        <source>Copy ID</source>
        <translation>ID をコピー</translation>
    </message>
</context>
<context>
    <name>RootShortcutItem</name>
    <message>
        <location filename="../src/root-search/shortcuts/shortcut-root-provider.cpp" line="+70"/>
        <location line="+11"/>
        <source>Shortcut</source>
        <translation>ショートカット</translation>
    </message>
</context>
<context>
    <name>RootUpdateSection</name>
    <message>
        <location filename="../src/builtins/root/root-search-sources.hpp" line="-21"/>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="-124"/>
        <source>Update</source>
        <translation>アップデート</translation>
    </message>
    <message>
        <location filename="../src/builtins/root/root-search-sources.cpp" line="-13"/>
        <source>Vicinae %1 is available</source>
        <translation>Vicinae %1 が利用可能です</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>You are running %1</source>
        <translation>現在のバージョン: %1</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>View Release Notes</source>
        <translation>リリースノートを表示</translation>
    </message>
</context>
<context>
    <name>RootViewHost</name>
    <message>
        <location filename="../src/builtins/root/root-view-host.hpp" line="+15"/>
        <source>Search for anything...</source>
        <translation>何でも検索...</translation>
    </message>
</context>
<context>
    <name>RunAppleShortcutAction</name>
    <message>
        <location filename="../src/root-search/apple-shortcuts/apple-shortcut-root-provider.cpp" line="-29"/>
        <source>Run Shortcut</source>
        <translation>ショートカットを実行</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed to start shortcut</source>
        <translation>ショートカットの開始に失敗しました</translation>
    </message>
</context>
<context>
    <name>RunExecutableAction</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="+50"/>
        <source>Run executable</source>
        <translation>実行ファイルを実行</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to give executable permission</source>
        <translation>実行権限の付与に失敗しました</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to start executable</source>
        <translation>実行ファイルの起動に失敗しました</translation>
    </message>
</context>
<context>
    <name>SaveAsAction</name>
    <message>
        <location filename="../src/actions/save-as-action.cpp" line="+36"/>
        <source>Save as…</source>
        <translation>名前を付けて保存…</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Saved %1</source>
        <translation>%1 を保存しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to save %1</source>
        <translation>%1 の保存に失敗しました</translation>
    </message>
</context>
<context>
    <name>SaveFileFallback</name>
    <message>
        <location filename="../src/ui/qml/launcher/SaveFileFallback.qml" line="+8"/>
        <source>Save as</source>
        <translation>名前を付けて保存</translation>
    </message>
</context>
<context>
    <name>ScreenshotActions</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshot-actions.cpp" line="+15"/>
        <source>Refresh</source>
        <translation>更新</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cannot paste</source>
        <translation>ペーストできません</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Allow Accessibility access to paste into other apps.</source>
        <translation>他のアプリにペーストするにはアクセシビリティへのアクセスを許可してください。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not read recording</source>
        <translation>画面収録を読み込めませんでした</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not read screenshot</source>
        <translation>スクリーンショットを読み込めませんでした</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The file may have been moved or deleted.</source>
        <translation>ファイルが移動または削除された可能性があります。</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Could not paste recording</source>
        <translation>画面収録をペーストできませんでした</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not paste screenshot</source>
        <translation>スクリーンショットをペーストできませんでした</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recording copied</source>
        <translation>画面収録をコピーしました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Screenshot copied</source>
        <translation>スクリーンショットをコピーしました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not copy recording</source>
        <translation>画面収録をコピーできませんでした</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not copy screenshot</source>
        <translation>スクリーンショットをコピーできませんでした</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>No saved screenshots found</source>
        <translation>保存されたスクリーンショットが見つかりません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Take a screenshot and save it to a file first.</source>
        <translation>まずスクリーンショットを撮影してファイルに保存してください。</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Refreshing...</source>
        <translation>更新中...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Could not refresh all screenshots and recordings</source>
        <translation>すべてのスクリーンショットと画面収録を更新できませんでした</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Refreshed</source>
        <translation>更新しました</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Paste Recording</source>
        <translation>画面収録をペースト</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Paste Screenshot</source>
        <translation>スクリーンショットをペースト</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy Recording</source>
        <translation>画面収録をコピー</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Copy Screenshot</source>
        <translation>スクリーンショットをコピー</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Recording</source>
        <translation>画面収録を開く</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Open Screenshot</source>
        <translation>スクリーンショットを開く</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not open file</source>
        <translation>ファイルを開けませんでした</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Show in Finder</source>
        <translation>Finder で表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show in File Browser</source>
        <translation>ファイルブラウザーで表示</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not show file in file browser</source>
        <translation>ファイルブラウザーでファイルを表示できませんでした</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy File Path</source>
        <translation>ファイルパスをコピー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move to Trash</source>
        <translation>ゴミ箱に移動</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>File moved to Trash</source>
        <translation>ファイルをゴミ箱に移動しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not move file to Trash</source>
        <translation>ファイルをゴミ箱に移動できませんでした</translation>
    </message>
</context>
<context>
    <name>ScreenshotGridModel</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshot-grid-model.cpp" line="+80"/>
        <source>Today</source>
        <translation>今日</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yesterday</source>
        <translation>昨日</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Older</source>
        <translation>それ以前</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search Results</source>
        <translation>検索結果</translation>
    </message>
</context>
<context>
    <name>ScreenshotGridSource</name>
    <message>
        <location line="-79"/>
        <source>Screen Recording</source>
        <translation>画面収録</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Recording · %1</source>
        <translation>画面収録 · %1</translation>
    </message>
</context>
<context>
    <name>ScreenshotsExtension</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-extension.hpp" line="+17"/>
        <source>Screenshots</source>
        <translation>スクリーンショット</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search and share saved screenshots and screen recordings.</source>
        <translation>保存されたスクリーンショットや画面収録を検索して共有します。</translation>
    </message>
</context>
<context>
    <name>ScreenshotsView</name>
    <message>
        <location filename="../src/ui/qml/views/ScreenshotsView.qml" line="+10"/>
        <source>No screenshots or recordings found</source>
        <translation>スクリーンショットや画面収録が見つかりません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a screenshot or screen recording to a file, or try another search.</source>
        <translation>スクリーンショットや画面収録をファイルに保存するか、別のキーワードで検索してください。</translation>
    </message>
</context>
<context>
    <name>ScreenshotsViewHost</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-view-host.cpp" line="+13"/>
        <source>Search screenshots and recordings...</source>
        <translation>スクリーンショットと画面収録を検索...</translation>
    </message>
</context>
<context>
    <name>ScriptExecutorViewHost</name>
    <message>
        <location filename="../src/script/script-executor-view-host.cpp" line="+79"/>
        <source>Script execution failed: %1</source>
        <translation>スクリプトの実行に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Running... (%1s ago)</source>
        <translation>実行中... (%1秒前)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Done in %1s (exit=%2)</source>
        <translation>%1秒で完了 (exit=%2)</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+9"/>
        <source>Script process killed</source>
        <translation>スクリプトのプロセスを終了しました</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Running...</source>
        <translation>実行中...</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Kill process</source>
        <translation>プロセスを強制終了</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run script again</source>
        <translation>スクリプトを再実行</translation>
    </message>
</context>
<context>
    <name>ScriptPreferences</name>
    <message>
        <location filename="../src/root-search/scripts/script-root-provider.hpp" line="+137"/>
        <source>Custom directories</source>
        <translation>カスタムディレクトリ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Additional list of directories to source scripts from. These directories always take precedence over the default system ones</source>
        <translation>スクリプトの読み込み元として追加するディレクトリのリストです。これらのディレクトリはデフォルトのシステムディレクトリより常に優先されます</translation>
    </message>
</context>
<context>
    <name>ScriptRootItem</name>
    <message>
        <location line="-112"/>
        <location line="+87"/>
        <source>Script</source>
        <translation>スクリプト</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Mode</source>
        <translation>モード</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Path</source>
        <translation>パス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Author</source>
        <translation>作成者</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open script directory</source>
        <translation>スクリプトディレクトリを開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy path to script</source>
        <translation>スクリプトのパスをコピー</translation>
    </message>
</context>
<context>
    <name>ScriptRootProvider</name>
    <message>
        <location line="+64"/>
        <source>Script Commands</source>
        <translation>スクリプトコマンド</translation>
    </message>
</context>
<context>
    <name>SearchBar</name>
    <message>
        <location filename="../src/ui/qml/launcher/SearchBar.qml" line="+368"/>
        <source>Ask AI</source>
        <translation>AI に質問</translation>
    </message>
</context>
<context>
    <name>SearchBrowserBookmarksCommand</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="+31"/>
        <source>Search Browser Bookmarks</source>
        <translation>ブラウザーのブックマークを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search bookmarks from all connected browsers</source>
        <translation>接続されたすべてのブラウザーからブックマークを検索</translation>
    </message>
</context>
<context>
    <name>SearchBrowserHistoryCommand</name>
    <message>
        <location line="+15"/>
        <source>Search Browser History</source>
        <translation>ブラウザーの履歴を検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search browsing history from all connected browsers</source>
        <translation>接続されたすべてのブラウザーから閲覧履歴を検索</translation>
    </message>
</context>
<context>
    <name>SearchBrowserTabsCommand</name>
    <message>
        <location line="-33"/>
        <source>Search Browser Tabs</source>
        <translation>ブラウザーのタブを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search tabs from all connected browsers</source>
        <translation>接続されたすべてのブラウザーからタブを検索</translation>
    </message>
</context>
<context>
    <name>SearchEmojiCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/search-emoji-command.hpp" line="+16"/>
        <source>Search Emojis &amp; Symbols</source>
        <translation>絵文字と記号を検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search for any emoji or symbol</source>
        <translation>絵文字や記号を検索</translation>
    </message>
</context>
<context>
    <name>SearchEmojiGridSource</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.hpp" line="-20"/>
        <source>Results (%1)</source>
        <translation>検索結果 (%1)</translation>
    </message>
</context>
<context>
    <name>SearchFilesCommand</name>
    <message>
        <location filename="../src/builtins/file/file-extension.hpp" line="-34"/>
        <source>Search Files</source>
        <translation>ファイルを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search files on your system</source>
        <translation>システム上のファイルを検索</translation>
    </message>
</context>
<context>
    <name>SearchFilesView</name>
    <message>
        <location filename="../src/ui/qml/views/SearchFilesView.qml" line="+37"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Path</source>
        <translation>パス</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Type</source>
        <translation>種類</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Last modified</source>
        <translation>最終更新日時</translation>
    </message>
</context>
<context>
    <name>SearchFilesViewHost</name>
    <message>
        <location filename="../src/builtins/file/search-files-view-host.cpp" line="+55"/>
        <source>Search for files...</source>
        <translation>ファイルを検索...</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+4"/>
        <source>Direct file path</source>
        <translation>ファイルパス直接指定</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Recently Accessed</source>
        <translation>最近アクセスした項目</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Recently Modified</source>
        <translation>最近変更された項目</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Results</source>
        <translation>検索結果</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>All</source>
        <translation>すべて</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Other</source>
        <translation>その他</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Directories</source>
        <translation>ディレクトリ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Images</source>
        <translation>画像</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Videos</source>
        <translation>動画</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Audio</source>
        <translation>オーディオ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Documents</source>
        <translation>書類</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Archives</source>
        <translation>アーカイブ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Applications</source>
        <translation>アプリケーション</translation>
    </message>
</context>
<context>
    <name>SearchMenuBarCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/search-menu-bar-command.hpp" line="+11"/>
        <source>Search Menu Bar Items</source>
        <translation>メニューバー項目を検索</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search and run menu bar items of the frontmost application</source>
        <translation>最前面のアプリケーションのメニューバー項目を検索して実行</translation>
    </message>
</context>
<context>
    <name>SearchNotesCommand</name>
    <message>
        <location filename="../src/builtins/notes/notes-extension.hpp" line="-54"/>
        <source>Search Notes</source>
        <translation>メモを検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find, edit, and manage your notes.</source>
        <translation>メモの検索、編集、管理を行います。</translation>
    </message>
</context>
<context>
    <name>SearchScreenshotsCommand</name>
    <message>
        <location filename="../src/builtins/screenshots/screenshots-extension.hpp" line="-38"/>
        <source>Search Screenshots</source>
        <translation>スクリーンショットを検索</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search and share saved screenshots and screen recordings.</source>
        <translation>保存されたスクリーンショットや画面収録を検索して共有します。</translation>
    </message>
</context>
<context>
    <name>SearchTrayCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/search-tray-command.hpp" line="+10"/>
        <source>Search Tray</source>
        <translation>トレイを検索</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse system tray items and trigger their menu actions</source>
        <translation>システムトレイ項目を参照してメニューアクションを実行</translation>
    </message>
</context>
<context>
    <name>SearchTrayViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/search-tray-view-host.hpp" line="+122"/>
        <source>Search tray items...</source>
        <translation>トレイ項目を検索...</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Attention</source>
        <translation>要確認</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Browse Menu</source>
        <translation>メニューを参照</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Activate</source>
        <translation>アクティブ化</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Secondary Activate</source>
        <translation>セカンダリアクション</translation>
    </message>
</context>
<context>
    <name>SelectionToolbar</name>
    <message>
        <location filename="../../lib/markdown-editor/SelectionToolbar.qml" line="+23"/>
        <source>Text formatting</source>
        <translation>テキスト書式</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Heading</source>
        <translation>見出し</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Bold</source>
        <translation>太字</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Italic</source>
        <translation>斜体</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Strikethrough</source>
        <translation>取り消し線</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Link</source>
        <translation>リンク</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Inline Code</source>
        <translation>インラインコード</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Code Block</source>
        <translation>コードブロック</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Bulleted List</source>
        <translation>箇条書きリスト</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Numbered List</source>
        <translation>番号付きリスト</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Task List</source>
        <translation>タスクリスト</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Quote</source>
        <translation>引用</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Heading %1</source>
        <translation>見出し %1</translation>
    </message>
</context>
<context>
    <name>SetAppFont</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="-15"/>
        <source>Set as vicinae font</source>
        <translation>Vicinae のフォントに設定</translation>
    </message>
</context>
<context>
    <name>SetDefaultBrowser</name>
    <message>
        <location filename="../src/builtins/system/system-extension.hpp" line="+119"/>
        <source>Set Default Browser</source>
        <translation>デフォルトのブラウザーを設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the default system web browser</source>
        <translation>システムのデフォルト Web ブラウザーを変更</translation>
    </message>
</context>
<context>
    <name>SetDefaultBrowserViewHost</name>
    <message>
        <location filename="../src/builtins/system/set-default-browser-view-host.hpp" line="+22"/>
        <source>Select a web browser...</source>
        <translation>Web ブラウザーを選択...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Available web browsers</source>
        <translation>利用可能な Web ブラウザー</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Set as default browser</source>
        <translation>デフォルトのブラウザーに設定</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Default browser changed</source>
        <translation>デフォルトのブラウザーを変更しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to set default browser</source>
        <translation>デフォルトのブラウザーの設定に失敗しました</translation>
    </message>
</context>
<context>
    <name>SetDefaultTerminal</name>
    <message>
        <location filename="../src/builtins/system/system-extension.hpp" line="-11"/>
        <source>Set Default Terminal</source>
        <translation>デフォルトのターミナルを設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the default system terminal</source>
        <translation>システムのデフォルトターミナルを変更</translation>
    </message>
</context>
<context>
    <name>SetRootItemAliasAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.hpp" line="-34"/>
        <source>Set alias</source>
        <translation>エイリアスを設定</translation>
    </message>
</context>
<context>
    <name>SetRootItemShortcutAction</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="+103"/>
        <source>Set Global Shortcut</source>
        <translation>グローバルショートカットを設定</translation>
    </message>
</context>
<context>
    <name>SetThemeAction</name>
    <message>
        <location filename="../src/actions/theme-actions.cpp" line="+11"/>
        <source>Theme successfully updated</source>
        <translation>テーマを更新しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Set theme</source>
        <translation>テーマを設定</translation>
    </message>
</context>
<context>
    <name>SetThemeCommand</name>
    <message>
        <location filename="../src/builtins/theme/set-theme-command.hpp" line="+9"/>
        <source>Set Theme</source>
        <translation>テーマを設定</translation>
    </message>
</context>
<context>
    <name>SetVolumeCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+111"/>
        <source>Set Volume to %1%</source>
        <translation>音量を %1% に設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Set system volume to %1%</source>
        <translation>システムの音量を %1% に設定</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to set volume</source>
        <translation>音量の設定に失敗しました</translation>
    </message>
</context>
<context>
    <name>SetWallpaperAction</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="-55"/>
        <source>Set as wallpaper</source>
        <translation>壁紙に設定</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Wallpaper set</source>
        <translation>壁紙を設定しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to set wallpaper</source>
        <translation>壁紙の設定に失敗しました</translation>
    </message>
</context>
<context>
    <name>SettingsPreferenceForm</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsPreferenceForm.qml" line="+105"/>
        <source>Edit</source>
        <translation>編集</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>Select an app…</source>
        <translation>アプリを選択…</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Add app…</source>
        <translation>アプリを追加…</translation>
    </message>
</context>
<context>
    <name>SettingsSidebar</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsSidebar.qml" line="+132"/>
        <source>Search...</source>
        <translation>検索...</translation>
    </message>
</context>
<context>
    <name>SettingsSidebarModel</name>
    <message>
        <location filename="../src/ui/settings/settings-sidebar-model.cpp" line="+94"/>
        <source>General</source>
        <translation>一般</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Appearance</source>
        <translation>外観</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keybindings</source>
        <translation>キーバインド</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Advanced</source>
        <translation>詳細設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>About</source>
        <translation>情報</translation>
    </message>
</context>
<context>
    <name>SettingsSubpageRow</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsSubpageRow.qml" line="+16"/>
        <source>Manage</source>
        <translation>管理</translation>
    </message>
</context>
<context>
    <name>SettingsWindow</name>
    <message>
        <location filename="../src/ui/qml/settings/SettingsWindow.qml" line="+13"/>
        <source>General</source>
        <translation>一般</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Appearance</source>
        <translation>外観</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Keybindings</source>
        <translation>キーバインド</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Advanced</source>
        <translation>詳細設定</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>About</source>
        <translation>情報</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Vicinae Settings</source>
        <translation>Vicinae 設定</translation>
    </message>
    <message>
        <location line="+186"/>
        <source>Imported from Raycast</source>
        <translation>Raycast からインポート</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>From the Vicinae store</source>
        <translation>Vicinae ストアから取得</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Locally installed extension</source>
        <translation>ローカルにインストールされた拡張機能</translation>
    </message>
</context>
<context>
    <name>ShortcutExtension</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-extension.hpp" line="+11"/>
        <source>Manage Shortcuts</source>
        <translation>ショートカットを管理</translation>
    </message>
</context>
<context>
    <name>ShortcutField</name>
    <message>
        <location filename="../src/ui/qml/form/ShortcutField.qml" line="+16"/>
        <source>Record shortcut</source>
        <translation>ショートカットを記録</translation>
    </message>
</context>
<context>
    <name>ShortcutFormView</name>
    <message>
        <location filename="../src/ui/qml/views/ShortcutFormView.qml" line="+15"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Shortcut Name</source>
        <translation>ショートカット名</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The URL that will be opened by the specified app. You can make it dynamic by using placeholders such as {argument}.</source>
        <translation>指定したアプリで開く URL です。{argument} などのプレースホルダーを使って動的に指定できます。</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Open with</source>
        <translation>開くアプリ</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Icon</source>
        <translation>アイコン</translation>
    </message>
</context>
<context>
    <name>ShortcutFormViewHost</name>
    <message>
        <location filename="../src/builtins/shortcut/shortcut-form-view-host.cpp" line="+46"/>
        <source>Submit</source>
        <translation>送信</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Copy of %1</source>
        <translation>%1 のコピー</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>「%1」を編集</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Duplicate &quot;%1&quot;</source>
        <translation>「%1」を複製</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+109"/>
        <location line="+43"/>
        <source>Default</source>
        <translation>デフォルト</translation>
    </message>
    <message>
        <location line="-136"/>
        <source>Selected Text</source>
        <translation>選択中のテキスト</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clipboard Text</source>
        <translation>クリップボードのテキスト</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Argument</source>
        <translation>引数</translation>
    </message>
    <message>
        <location line="+25"/>
        <location line="+5"/>
        <location line="+5"/>
        <source>Required</source>
        <translation>必須</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Validation failed</source>
        <translation>検証に失敗しました</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to update shortcut</source>
        <translation>ショートカットの更新に失敗しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Shortcut updated</source>
        <translation>ショートカットを更新しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to create shortcut</source>
        <translation>ショートカットの作成に失敗しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Shortcut created</source>
        <translation>ショートカットを作成しました</translation>
    </message>
</context>
<context>
    <name>ShortcutRecorderCapture</name>
    <message>
        <location filename="../src/ui/qml/form/ShortcutRecorderCapture.qml" line="+28"/>
        <location line="+14"/>
        <location line="+81"/>
        <source>Recording...</source>
        <translation>記録中…</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Keybind updated</source>
        <translation>キーバインドを更新しました</translation>
    </message>
</context>
<context>
    <name>ShortcutRecorderPanel</name>
    <message>
        <location filename="../src/ui/qml/actions/ShortcutRecorderPanel.qml" line="+108"/>
        <source>Press Backspace to remove the current shortcut</source>
        <translation>Backspace を押して現在のショートカットを削除</translation>
    </message>
</context>
<context>
    <name>ShortcutRootProvider</name>
    <message>
        <location filename="../src/root-search/shortcuts/shortcut-root-provider.cpp" line="+42"/>
        <source>Shortcuts</source>
        <translation>ショートカット</translation>
    </message>
</context>
<context>
    <name>ShortcutsSettingsPage</name>
    <message>
        <location filename="../src/ui/qml/settings/ShortcutsSettingsPage.qml" line="+61"/>
        <source>Keybindings</source>
        <translation>キーバインド</translation>
    </message>
    <message>
        <location line="+78"/>
        <source>Record Shortcut</source>
        <translation>ショートカットを記録</translation>
    </message>
</context>
<context>
    <name>SkipUpdateVersionAction</name>
    <message>
        <location filename="../src/services/update/update-service.cpp" line="+8"/>
        <source>Skip This Version</source>
        <translation>このバージョンをスキップ</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Skipped %1</source>
        <translation>%1 をスキップしました</translation>
    </message>
</context>
<context>
    <name>SleepCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+94"/>
        <source>Put System to Sleep</source>
        <translation>システムをスリープ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put system to sleep</source>
        <translation>システムをスリープ状態にする</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>System can&apos;t sleep</source>
        <translation>システムをスリープできません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to sleep</source>
        <translation>スリープに失敗しました</translation>
    </message>
</context>
<context>
    <name>SnippetDatabase</name>
    <message>
        <location filename="../src/services/snippet/snippet-db.cpp" line="+76"/>
        <location line="+87"/>
        <source>keyword already assigned to &quot;%1&quot;</source>
        <translation>キーワードはすでに「%1」に割り当てられています</translation>
    </message>
    <message>
        <location line="-80"/>
        <location line="+87"/>
        <source>voice phrase already assigned to &quot;%1&quot;</source>
        <translation>音声フレーズはすでに「%1」に割り当てられています</translation>
    </message>
    <message>
        <location line="-72"/>
        <source>No snippet with that ID</source>
        <translation>その ID のスニペットはありません</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No such snippet</source>
        <translation>該当するスニペットがありません</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Snippet limit reached (%1)</source>
        <translation>スニペットの上限に達しました (%1)</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Failed to save snippets on disk: %1</source>
        <translation>スニペットをディスクに保存できませんでした: %1</translation>
    </message>
</context>
<context>
    <name>SnippetExtension</name>
    <message>
        <location filename="../src/builtins/snippet/snippet-extension.hpp" line="+10"/>
        <source>Snippets</source>
        <translation>スニペット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Text expansion and snippet management</source>
        <translation>テキスト展開とスニペット管理</translation>
    </message>
</context>
<context>
    <name>SnippetFormView</name>
    <message>
        <location filename="../src/ui/qml/views/SnippetFormView.qml" line="+29"/>
        <source>Title</source>
        <translation>タイトル</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Euro symbol</source>
        <translation>ユーロ記号</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Content</source>
        <translation>内容</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You can use {dynamic placeholders} to make the content dynamic: &lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;learn more&lt;/a&gt;.</source>
        <translation>{動的プレースホルダー}を使って内容を動的にできます: &lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;詳細を見る&lt;/a&gt;</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Keyword</source>
        <translation>キーワード</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Typing this keyword anywhere will result in it being replaced by the content of the snippet.</source>
        <translation>どこでもこのキーワードを入力すると、スニペットの内容に置き換わります。</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The snippet server is not running. Keyword expansion is unavailable. &lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;Learn more&lt;/a&gt;.</source>
        <translation>スニペットサーバーが実行されていません。キーワード展開は利用できません。&lt;a href=&quot;https://docs.vicinae.com/snippets&quot;&gt;詳細を見る&lt;/a&gt;</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>If a keyword is typed, it will only be expanded after space or punctuation.</source>
        <translation>キーワードの入力後、スペースまたは句読点を入力したときにのみ展開します。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Expand as word</source>
        <translation>単語として展開</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Voice phrase</source>
        <translation>音声フレーズ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Dictating exactly this phrase inserts the snippet instead.</source>
        <translation>このフレーズをそのまま音声入力すると、代わりにスニペットを挿入します。</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>euro symbol</source>
        <translation>ユーロ記号</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Applications</source>
        <translation>アプリケーション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Restrict the keyword and voice phrase to specific applications. By default, they work everywhere.</source>
        <translation>キーワードと音声フレーズの使用を特定のアプリケーションに制限します。デフォルトではどこでも動作します。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>+ Add app…</source>
        <translation>+ アプリを追加…</translation>
    </message>
</context>
<context>
    <name>SnippetFormViewHost</name>
    <message>
        <location filename="../src/builtins/snippet/snippet-form-view-host.cpp" line="+33"/>
        <source>Submit</source>
        <translation>送信</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Copy of %1</source>
        <translation>%1 のコピー</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Edit &quot;%1&quot;</source>
        <translation>「%1」を編集</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Duplicate &quot;%1&quot;</source>
        <translation>「%1」を複製</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>2 chars min.</source>
        <translation>2文字以上</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Content should not be empty</source>
        <translation>内容を入力してください</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Only one {cursor} placeholder is allowed</source>
        <translation>{cursor} プレースホルダーは 1 つだけ使用できます</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Must contain a letter or a number</source>
        <translation>文字または数字を 1 つ以上含める必要があります</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Already used by &quot;%1&quot;</source>
        <translation>「%1」で既に使用されています</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Validation failed</source>
        <translation>検証に失敗しました</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Snippet updated</source>
        <translation>スニペットを更新しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Snippet successfully created</source>
        <translation>スニペットを作成しました</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cursor Position</source>
        <translation>カーソル位置</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clipboard Text</source>
        <translation>クリップボードのテキスト</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Date</source>
        <translation>日付</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Argument</source>
        <translation>引数</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>PowerShell Command</source>
        <translation>PowerShell コマンド</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Shell Command</source>
        <translation>シェルコマンド</translation>
    </message>
</context>
<context>
    <name>SoftRebootCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="-99"/>
        <source>Soft Reboot System</source>
        <translation>システムをソフト再起動</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Soft reboot the system, which usually means only userspace is rebooted.</source>
        <translation>システムをソフト再起動します（通常はユーザー空間のみを再起動します）。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System can&apos;t soft reboot</source>
        <translation>システムをソフト再起動できません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to soft reboot</source>
        <translation>ソフト再起動に失敗しました</translation>
    </message>
</context>
<context>
    <name>SponsorVicinaeCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="-118"/>
        <source>Donate to Vicinae</source>
        <translation>Vicinae に寄付</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open link to Vicinae&apos;s GitHub sponsor page</source>
        <translation>Vicinae の GitHub スポンサーページを開く</translation>
    </message>
</context>
<context>
    <name>StoreDetailView</name>
    <message>
        <location filename="../src/ui/qml/views/StoreDetailView.qml" line="+208"/>
        <source>Installed</source>
        <translation>インストール済み</translation>
    </message>
    <message>
        <location line="+171"/>
        <source>Description</source>
        <translation>説明</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Commands</source>
        <translation>コマンド</translation>
    </message>
    <message>
        <location line="+78"/>
        <source>Open README</source>
        <translation>README を開く</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Last update</source>
        <translation>最終更新</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Contributors</source>
        <translation>貢献者</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Categories</source>
        <translation>カテゴリ</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Source Code</source>
        <translation>ソースコード</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>View Code</source>
        <translation>コードを見る</translation>
    </message>
</context>
<context>
    <name>StoreIntroPreferences</name>
    <message>
        <location filename="../src/builtins/vicinae/store-intro-preferences.hpp" line="+12"/>
        <source>Always show intro</source>
        <translation>常にイントロを表示</translation>
    </message>
</context>
<context>
    <name>SuspendCommand</name>
    <message>
        <location filename="../src/builtins/power-management/power-management-extension.cpp" line="+36"/>
        <source>Suspend System</source>
        <translation>システムをサスペンド</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Suspend the system to RAM. Unlike hibernation, this does not turn the computer off and will break on power loss.</source>
        <translation>システムを RAM にサスペンドします。休止状態とは異なり電源は切れず、電源喪失時に状態が失われます。</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>System cannot suspend</source>
        <translation>システムをサスペンドできません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to suspend</source>
        <translation>サスペンドに失敗しました</translation>
    </message>
</context>
<context>
    <name>SwitchWindowsCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+89"/>
        <source>Switch Windows</source>
        <translation>ウィンドウを切り替え</translation>
    </message>
</context>
<context>
    <name>SwitchWindowsSection</name>
    <message>
        <location filename="../src/builtins/wm/switch-windows-model.hpp" line="+28"/>
        <source>Open Windows</source>
        <translation>開いているウィンドウ</translation>
    </message>
    <message>
        <location filename="../src/builtins/wm/switch-windows-model.cpp" line="+19"/>
        <source>WS %1</source>
        <translation>ワークスペース %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Window Actions</source>
        <translation>ウィンドウ操作</translation>
    </message>
</context>
<context>
    <name>SwitchWindowsViewHost</name>
    <message>
        <location filename="../src/builtins/wm/switch-windows-view-host.cpp" line="+12"/>
        <source>Search open window...</source>
        <translation>開いているウィンドウを検索…</translation>
    </message>
</context>
<context>
    <name>SwitchWorkspacesCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+11"/>
        <source>Switch Desktops</source>
        <translation>デスクトップを切り替え</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Switch Workspaces</source>
        <translation>ワークスペースを切り替え</translation>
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
            <numerusform>%n 個のウィンドウ</numerusform>
        </translation>
    </message>
    <message>
        <location line="+0"/>
        <source>empty</source>
        <translation>空</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Switch to desktop</source>
        <translation>デスクトップに切り替え</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Switch to workspace</source>
        <translation>ワークスペースに切り替え</translation>
    </message>
</context>
<context>
    <name>SwitchWorkspacesViewHost</name>
    <message>
        <location filename="../src/builtins/wm/switch-workspaces-view-host.hpp" line="+16"/>
        <source>Open Workspaces</source>
        <translation>開いているワークスペース</translation>
    </message>
    <message>
        <location filename="../src/builtins/wm/switch-workspaces-view-host.cpp" line="+13"/>
        <source>Search desktops...</source>
        <translation>デスクトップを検索…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Search workspaces...</source>
        <translation>ワークスペースを検索…</translation>
    </message>
</context>
<context>
    <name>SystemBrowseApps</name>
    <message>
        <location filename="../src/builtins/system/system-extension.hpp" line="-17"/>
        <source>Browse Apps</source>
        <translation>アプリを参照</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Browse all applications that are installed on the system</source>
        <translation>システムにインストールされているすべてのアプリケーションを参照</translation>
    </message>
</context>
<context>
    <name>SystemExtension</name>
    <message>
        <location line="+39"/>
        <source>System</source>
        <translation>システム</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>System-related commands</source>
        <translation>システム関連のコマンド</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Bash</source>
        <translation>Bash</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run shell commands on your computer.</source>
        <translation>コンピューター上でシェルコマンドを実行します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Open</source>
        <translation>開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open files, folders and links with their default application.</source>
        <translation>ファイル、フォルダー、リンクをデフォルトのアプリケーションで開きます。</translation>
    </message>
</context>
<context>
    <name>SystemRunCommand</name>
    <message>
        <location line="-126"/>
        <source>Run Terminal Program</source>
        <translation>ターミナルプログラムを実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run a program in a terminal window</source>
        <translation>ターミナルウィンドウでプログラムを実行</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>command</source>
        <translation>コマンド</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Not a valid executable</source>
        <translation>有効な実行可能ファイルではありません</translation>
    </message>
</context>
<context>
    <name>SystemRunPreferences</name>
    <message>
        <location filename="../src/builtins/system/system-run-model.hpp" line="-41"/>
        <source>Default Action</source>
        <translation>デフォルトアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default action to run on pressing return</source>
        <translation>Return キーを押したときに実行されるデフォルトアクション</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run in terminal</source>
        <translation>ターミナルで実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run in terminal (hold)</source>
        <translation>ターミナルで実行（終了後に保持）</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run directly</source>
        <translation>直接実行</translation>
    </message>
</context>
<context>
    <name>SystemRunViewHost</name>
    <message>
        <location filename="../src/builtins/system/system-run-view-host.cpp" line="+19"/>
        <source>Search for a program to execute...</source>
        <translation>実行するプログラムを検索…</translation>
    </message>
</context>
<context>
    <name>TextRewrite</name>
    <message>
        <location filename="../src/services/ai/text-rewrite.cpp" line="+28"/>
        <source>The model took too long to respond.</source>
        <translation>モデルの応答がタイムアウトしました。</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>The model is not available.</source>
        <translation>このモデルは利用できません。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This model can&apos;t read images.</source>
        <translation>このモデルは画像を読み取れません。</translation>
    </message>
    <message>
        <location line="+20"/>
        <location line="+12"/>
        <source>Could not start the rewrite.</source>
        <translation>書き換えを開始できませんでした。</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>The model returned an empty response.</source>
        <translation>モデルが空の応答を返しました。</translation>
    </message>
</context>
<context>
    <name>ThemeExtension</name>
    <message>
        <location filename="../src/builtins/theme/theme-extension.hpp" line="+9"/>
        <source>Theme</source>
        <translation>テーマ</translation>
    </message>
</context>
<context>
    <name>ThemeSection</name>
    <message>
        <location filename="../src/builtins/theme/theme-list-model.cpp" line="+22"/>
        <source>Default theme description</source>
        <translation>デフォルトテーマの説明</translation>
    </message>
    <message>
        <location line="+64"/>
        <source>Open theme file</source>
        <translation>テーマファイルを開く</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy ID</source>
        <translation>ID をコピー</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy path</source>
        <translation>パスをコピー</translation>
    </message>
</context>
<context>
    <name>ThemeViewHost</name>
    <message>
        <location filename="../src/builtins/theme/theme-view-host.cpp" line="+22"/>
        <source>Search for a theme...</source>
        <translation>テーマを検索…</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Current Theme</source>
        <translation>現在のテーマ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Available Themes</source>
        <translation>利用可能なテーマ</translation>
    </message>
</context>
<context>
    <name>ToggleFloatingWindowCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="-54"/>
        <source>Toggle Floating</source>
        <translation>フローティングを切り替え</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Active window is not on the current workspace</source>
        <translation>アクティブウィンドウが現在のワークスペースにありません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No window to toggle</source>
        <translation>切り替えるウィンドウがありません</translation>
    </message>
</context>
<context>
    <name>ToggleFullscreenWindowCommand</name>
    <message>
        <location line="-44"/>
        <source>Toggle Fullscreen</source>
        <translation>フルスクリーンを切り替え</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Active window is not on the current workspace</source>
        <translation>アクティブウィンドウが現在のワークスペースにありません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No window to fullscreen</source>
        <translation>フルスクリーンにするウィンドウがありません</translation>
    </message>
</context>
<context>
    <name>ToggleItemAsFavorite</name>
    <message>
        <location filename="../src/actions/root-search-actions.cpp" line="-86"/>
        <source>Remove from favorites</source>
        <translation>お気に入りから削除</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add to favorites</source>
        <translation>お気に入りに追加</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Successfuly added to favorites</source>
        <translation>お気に入りに追加しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Successfuly removed from favorites</source>
        <translation>お気に入りから削除しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed to add to favorites</source>
        <translation>お気に入りへの追加に失敗しました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove from favorites</source>
        <translation>お気に入りからの削除に失敗しました</translation>
    </message>
</context>
<context>
    <name>ToggleMuteCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="+11"/>
        <source>Toggle Mute</source>
        <translation>ミュートを切り替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mute or unmute system audio</source>
        <translation>システムオーディオをミュートまたはミュート解除</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed to toggle mute</source>
        <translation>ミュートの切り替えに失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Muted</source>
        <translation>ミュート中</translation>
    </message>
</context>
<context>
    <name>ToggleOverviewCommand</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+34"/>
        <source>Toggle Overview</source>
        <translation>オーバービューを切り替え</translation>
    </message>
</context>
<context>
    <name>ToolApprovalPanel</name>
    <message>
        <location filename="../src/ui/qml/controls/ToolApprovalPanel.qml" line="+28"/>
        <source>Allow %1 to run?</source>
        <translation>%1 の実行を許可しますか？</translation>
    </message>
    <message>
        <location line="+63"/>
        <source>Deny</source>
        <translation>拒否</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Always Allow</source>
        <translation>常に許可</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Allow Once</source>
        <translation>1 回だけ許可</translation>
    </message>
</context>
<context>
    <name>ToolInvocation</name>
    <message>
        <location filename="../src/ui/qml/controls/ToolInvocation.qml" line="+59"/>
        <source>Show Arguments</source>
        <translation>引数を表示</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>No output</source>
        <translation>出力なし</translation>
    </message>
</context>
<context>
    <name>ToolInvocationHeader</name>
    <message>
        <location filename="../src/ui/qml/controls/ToolInvocationHeader.qml" line="+27"/>
        <source>Running…</source>
        <translation>実行中…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for approval</source>
        <translation>承認待ち</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Declined</source>
        <translation>拒否済み</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Completed</source>
        <translation>完了</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed</source>
        <translation>失敗</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cancelled</source>
        <translation>キャンセル済み</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Queued</source>
        <translation>待機中</translation>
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
        <translation>ツールの詳細を折りたたむ</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Expand tool details</source>
        <translation>ツールの詳細を展開</translation>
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
        <translation>設定</translation>
    </message>
</context>
<context>
    <name>TranscribeCommand</name>
    <message>
        <location filename="../src/builtins/dictation/dictation-command.hpp" line="+14"/>
        <source>Dictate</source>
        <translation>音声入力</translation>
    </message>
    <message>
        <location filename="../src/builtins/dictation/dictation-command.cpp" line="+46"/>
        <source>Could not start recording</source>
        <translation>録音を開始できませんでした</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Could not paste, copied to clipboard</source>
        <translation>ペーストできなかったためクリップボードにコピーしました</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Allow microphone access</source>
        <translation>マイクへのアクセスを許可</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation needs to hear you. Turn on the microphone for Vicinae in System Settings, then try again.</source>
        <translation>音声入力にはマイクが必要です。システム設定で Vicinae のマイクをオンにしてから再試行してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open System Settings</source>
        <translation>システム設定を開く</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Set up dictation</source>
        <translation>音声入力を設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dictation needs a speech model before it can turn your voice into text. Install one that runs on this machine, or add an AI provider that offers transcription.</source>
        <translation>音声をテキストに変換するには音声認識モデルが必要です。このマシンで動作するモデルをインストールするか、文字起こし対応の AI プロバイダーを追加してください。</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open AI Settings</source>
        <translation>AI 設定を開く</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Choose a transcription model</source>
        <translation>文字起こしモデルを選択</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick the model dictation should use from the dictation settings. You can change it at any time.</source>
        <translation>音声入力設定から使用するモデルを選択してください。いつでも変更できます。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open Dictation Settings</source>
        <translation>音声入力設定を開く</translation>
    </message>
</context>
<context>
    <name>TranscribeViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/transcribe-view-host.cpp" line="+21"/>
        <location line="+40"/>
        <source>Recording</source>
        <translation>録音中</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Rewriting</source>
        <translation>書き換え中</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Transcribing</source>
        <translation>文字起こし中</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Stop &amp; Transcribe</source>
        <translation>停止して文字起こし</translation>
    </message>
</context>
<context>
    <name>TranscriptionSession</name>
    <message>
        <location filename="../src/services/dictation/transcription-session.cpp" line="+46"/>
        <source>Microphone stopped</source>
        <translation>マイクを停止しました</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Could not start recording</source>
        <translation>録音を開始できませんでした</translation>
    </message>
    <message>
        <location line="+68"/>
        <location line="+31"/>
        <source>Nothing to transcribe</source>
        <translation>文字起こしする内容がありません</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Transcription failed</source>
        <translation>文字起こしに失敗しました</translation>
    </message>
</context>
<context>
    <name>TrayMenuViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/search-tray-view-host.hpp" line="-122"/>
        <source>Search menu...</source>
        <translation>メニューを検索…</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Trigger</source>
        <translation>実行</translation>
    </message>
</context>
<context>
    <name>TrayService</name>
    <message>
        <location filename="../src/services/tray/tray-service.cpp" line="+10"/>
        <source>Toggle Vicinae</source>
        <translation>Vicinae を切り替え</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>About Vicinae</source>
        <translation>Vicinae について</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Check for Updates…</source>
        <translation>アップデートを確認…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Update Available: %1</source>
        <translation>アップデート利用可能: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Settings…</source>
        <translation>設定…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Preferences…</source>
        <translation>設定…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sponsor Vicinae</source>
        <translation>Vicinae を支援</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Join the Discord</source>
        <translation>Discord に参加</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Follow on X</source>
        <translation>X でフォロー</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Quit Vicinae</source>
        <translation>Vicinae を終了</translation>
    </message>
</context>
<context>
    <name>UninstallAppAction</name>
    <message>
        <location filename="../src/actions/app-actions.cpp" line="+20"/>
        <source>Uninstall Application</source>
        <translation>アプリケーションをアンインストール</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed to uninstall %1</source>
        <translation>%1 のアンインストールに失敗しました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Uninstalled %1</source>
        <translation>%1 をアンインストールしました</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed to quit %1</source>
        <translation>%1 の終了に失敗しました</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 did not quit, uninstall cancelled</source>
        <translation>%1 が終了しなかったため、アンインストールをキャンセルしました</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>%1 is running. It will be quit and moved to the trash.</source>
        <translation>%1 は実行中です。終了してからゴミ箱に移動します。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The application will be moved to the trash.</source>
        <translation>アプリケーションをゴミ箱に移動します。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Uninstall %1?</source>
        <translation>%1 をアンインストールしますか？</translation>
    </message>
</context>
<context>
    <name>UninstallExtensionAction</name>
    <message>
        <location filename="../src/actions/extension-actions.cpp" line="+10"/>
        <source>Are you sure?</source>
        <translation>本当に実行しますか？</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>All this extension data will be permanently lost. If you just want the extension to not appear in the root search anymore, consider disabling it instead.</source>
        <translation>この拡張機能のデータはすべて完全に削除されます。ルート検索に表示しないようにしたいだけの場合は、代わりに無効化を検討してください。</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Uninstall</source>
        <translation>アンインストール</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Extension uninstalled</source>
        <translation>拡張機能をアンインストールしました</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to uninstall extension</source>
        <translation>拡張機能のアンインストールに失敗しました</translation>
    </message>
    <message>
        <location filename="../src/actions/extension-actions.hpp" line="+10"/>
        <source>Uninstall Extension</source>
        <translation>拡張機能をアンインストール</translation>
    </message>
</context>
<context>
    <name>UnpinCalculatorHistoryRecordAction</name>
    <message>
        <location filename="../src/actions/calculator-actions.hpp" line="-23"/>
        <source>Entry unpinned</source>
        <translation>項目のピン留めを解除しました</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unpin entry</source>
        <translation>ピン留めを解除</translation>
    </message>
</context>
<context>
    <name>UnpinEmojiAction</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="-45"/>
        <source>Unpin emoji</source>
        <translation>絵文字のピン留めを解除</translation>
    </message>
</context>
<context>
    <name>UpdateService</name>
    <message>
        <location filename="../src/services/update/update-service.cpp" line="-169"/>
        <source>Update installed</source>
        <translation>アップデートをインストールしました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Restarting…</source>
        <translation>再起動中…</translation>
    </message>
    <message>
        <location line="+90"/>
        <source>Downloading Vicinae %1…</source>
        <translation>Vicinae %1 をダウンロード中…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Downloading Vicinae %1… %2%</source>
        <translation>Vicinae %1 をダウンロード中… %2%</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Installing update…</source>
        <translation>アップデートをインストール中…</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Update failed</source>
        <translation>アップデートに失敗しました</translation>
    </message>
</context>
<context>
    <name>VicinaeExtension</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.cpp" line="+227"/>
        <source>Read Configuration</source>
        <translation>設定を読み取る</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Read the default and current Vicinae configuration.</source>
        <translation>デフォルトおよび現在の Vicinae 設定を読み取ります。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Change Configuration</source>
        <translation>設定を変更</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change your Vicinae configuration.</source>
        <translation>Vicinae の設定を変更します。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Read Themes</source>
        <translation>テーマを読み取る</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>List installed themes and read the theme file format.</source>
        <translation>インストール済みテーマの一覧取得とテーマファイル形式の読み取りを行います。</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Write Theme</source>
        <translation>テーマを書き込む</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create your own themes. Asks before replacing an existing one.</source>
        <translation>独自のテーマを作成します。既存のテーマを置き換える前に確認します。</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Set Theme</source>
        <translation>テーマを設定</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Switch the active theme.</source>
        <translation>有効なテーマを切り替えます。</translation>
    </message>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-extension.hpp" line="+11"/>
        <source>General vicinae-related commands.</source>
        <translation>Vicinae に関する一般的なコマンド。</translation>
    </message>
</context>
<context>
    <name>VicinaeHotkeyGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/vicinae-hotkey-global-shortcut-backend.cpp" line="+79"/>
        <source>Compositor does not support global hotkeys</source>
        <translation>コンポジターがグローバルホットキーに対応していません</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unsupported trigger key</source>
        <translation>非対応のトリガーキーです</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Hotkey binding was lost</source>
        <translation>ホットキーの割り当てが失われました</translation>
    </message>
</context>
<context>
    <name>VicinaeListInstalledExtensionsCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/list-installed-extensions-command.hpp" line="+11"/>
        <source>Show Installed Extensions</source>
        <translation>インストール済み拡張機能を表示</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show all third-party extensions that have been installed. This includes local extensions as well as extensions downloaded from the stores (vicinae and raycast).</source>
        <translation>インストール済みのすべてのサードパーティ拡張機能を表示します。ローカル拡張機能やストア（Vicinae / Raycast）からダウンロードした拡張機能も含まれます。</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreCommand</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-command.hpp" line="+15"/>
        <source>Install extensions from the Vicinae store</source>
        <translation>Vicinae ストアから拡張機能をインストール</translation>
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
# Vicinae Extension Store へようこそ

Vicinae Extension Store では、コアコントリビューターによって承認されたコミュニティ製の拡張機能を提供しています。

ここに掲載されているすべての拡張機能のソースコードは [vicinaehq/extensions](https://github.com/vicinaehq/extensions) リポジトリで公開されています。

独自の拡張機能を作成したい場合は、[ドキュメント](https://docs.vicinae.com/extensions/introduction)をご覧ください。ストアに適した拡張機能ができた場合は、ぜひご提出ください！
</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Continue to store</source>
        <translation>ストアへ進む</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreDetailHost</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-detail-host.cpp" line="+36"/>
        <source>Failed to load extension</source>
        <translation>拡張機能の読み込みに失敗しました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Could not fetch extension data from the store.</source>
        <translation>ストアから拡張機能データを取得できませんでした。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Extension not found</source>
        <translation>拡張機能が見つかりません</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>The extension &quot;%1&quot; could not be found in the store.</source>
        <translation>拡張機能「%1」はストアで見つかりませんでした。</translation>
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
        <translation>問題を報告</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreSection</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-model.cpp" line="+42"/>
        <source>Show details</source>
        <translation>詳細を表示</translation>
    </message>
</context>
<context>
    <name>VicinaeStoreViewHost</name>
    <message>
        <location filename="../src/builtins/vicinae/vicinae-store-view-host.cpp" line="+26"/>
        <source>Browse Vicinae extensions</source>
        <translation>Vicinae 拡張機能を参照</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Failed to fetch extensions</source>
        <translation>拡張機能の取得に失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Extensions</source>
        <translation>拡張機能</translation>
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
        <translation>単語登録</translation>
    </message>
</context>
<context>
    <name>VocabularyFormView</name>
    <message>
        <location filename="../src/ui/qml/views/VocabularyFormView.qml" line="+16"/>
        <source>Word</source>
        <translation>単語</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A name, term or acronym you dictate often and want transcribed exactly this way.</source>
        <translation>音声入力でよく使い、この表記どおりに文字起こししたい名前や用語、略語。</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Vicinae</source>
        <translation>Vicinae</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Hint</source>
        <translation>ヒント</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Optional. Helps rewrite styles understand this word, such as who a name refers to. Not used for transcription.</source>
        <translation>任意。この単語が誰の名前かなど、書き換えスタイルが文脈を理解するのに役立ちます。文字起こし自体には使用されません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>A launcher app, often misheard as &quot;Vicinity&quot;</source>
        <translation>「Vicinity」と誤認識されがちなランチャーアプリ</translation>
    </message>
</context>
<context>
    <name>VocabularyFormViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/vocabulary-form-view-host.cpp" line="+26"/>
        <source>Edit Word</source>
        <translation>単語を編集</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add Word to Vocabulary</source>
        <translation>単語を登録</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Save Word</source>
        <translation>単語を保存</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Add Word</source>
        <translation>単語を追加</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Enter a word</source>
        <translation>単語を入力</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Already in your vocabulary</source>
        <translation>すでに登録されています</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Keep the hint under %n character(s)</source>
        <translation>
            <numerusform>ヒントは %n 文字以内にしてください</numerusform>
        </translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Failed to save word</source>
        <translation>単語の保存に失敗しました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Failed to add word</source>
        <translation>単語の追加に失敗しました</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Word saved</source>
        <translation>単語を保存しました</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Added to vocabulary</source>
        <translation>単語を登録しました</translation>
    </message>
</context>
<context>
    <name>VocabularyViewHost</name>
    <message>
        <location filename="../src/builtins/dictation/vocabulary-view-host.hpp" line="+36"/>
        <source>Search vocabulary...</source>
        <translation>登録単語を検索…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No words yet</source>
        <translation>まだ単語がありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Words you add here help dictation spell them right.</source>
        <translation>ここに追加した単語は、音声入力で正確に表記されるようになります。</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Words ({count})</source>
        <translation>単語 ({count})</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Added %1</source>
        <translation>追加: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Edit Word</source>
        <translation>単語を編集</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Remove Word</source>
        <translation>単語を削除</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Failed to remove word</source>
        <translation>単語の削除に失敗しました</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove All Words</source>
        <translation>すべての単語を削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove all words?</source>
        <translation>すべての単語を削除しますか？</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your whole vocabulary will be lost forever.</source>
        <translation>登録された単語はすべて完全に失われます。</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove all</source>
        <translation>すべて削除</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Vocabulary cleared</source>
        <translation>単語帳をクリアしました</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Add Word</source>
        <translation>単語を追加</translation>
    </message>
</context>
<context>
    <name>VolumeDownCommand</name>
    <message>
        <location filename="../src/builtins/media/media-extension.hpp" line="-74"/>
        <source>Turn Volume Down</source>
        <translation>音量を下げる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Decrease system volume</source>
        <translation>システムの音量を下げます</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Invalid step value</source>
        <translation>無効なステップ値です</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to adjust volume</source>
        <translation>音量の調整に失敗しました</translation>
    </message>
</context>
<context>
    <name>VolumeUpCommand</name>
    <message>
        <location line="-61"/>
        <source>Turn Volume Up</source>
        <translation>音量を上げる</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Increase system volume</source>
        <translation>システムの音量を上げます</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Invalid step value</source>
        <translation>無効なステップ値です</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Failed to adjust volume</source>
        <translation>音量の調整に失敗しました</translation>
    </message>
</context>
<context>
    <name>WallpaperManager</name>
    <message>
        <location filename="../src/services/wallpaper/wallpaper-manager.cpp" line="+68"/>
        <source>Setting the wallpaper is not supported in the current environment</source>
        <translation>現在の環境では壁紙の設定がサポートされていません</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No such file: %1</source>
        <translation>ファイルが見つかりません: %1</translation>
    </message>
</context>
<context>
    <name>WinControlPanelRootItem</name>
    <message>
        <location filename="../src/root-search/control-panel/control-panel-root-provider.cpp" line="+104"/>
        <location line="+10"/>
        <source>Control Panel</source>
        <translation>コントロール パネル</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Where</source>
        <translation>場所</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open Applet</source>
        <translation>アプレットを開く</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Path</source>
        <translation>パスをコピー</translation>
    </message>
</context>
<context>
    <name>WinControlPanelRootProvider</name>
    <message>
        <location line="+51"/>
        <source>Control Panel</source>
        <translation>コントロール パネル</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Control Panel applets and system tasks.</source>
        <translation>コントロール パネルのアプレットとシステム タスク。</translation>
    </message>
</context>
<context>
    <name>WinControlPanelTaskRootItem</name>
    <message>
        <location line="-41"/>
        <location line="+11"/>
        <source>Control Panel</source>
        <translation>コントロール パネル</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Task ID</source>
        <translation>タスク ID</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Open</source>
        <translation>開く</translation>
    </message>
</context>
<context>
    <name>WinSettingsPage</name>
    <message>
        <location filename="../src/root-search/windows-settings/windows-settings-root-provider.cpp" line="-114"/>
        <source>Display</source>
        <translation>ディスプレイ</translation>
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
        <translation>システム</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Night Light</source>
        <translation>夜間モード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sound</source>
        <translation>サウンド</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Volume Mixer</source>
        <translation>音量ミキサー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notifications</source>
        <translation>通知</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Focus</source>
        <translation>フォーカス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Power &amp; Battery</source>
        <translation>電源とバッテリー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Storage</source>
        <translation>ストレージ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Nearby Sharing</source>
        <translation>近距離共有</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Multitasking</source>
        <translation>マルチタスク</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activation</source>
        <translation>ライセンス認証</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Troubleshoot</source>
        <translation>トラブルシューティング</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Recovery</source>
        <translation>回復</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Projecting to This PC</source>
        <translation>この PC へのプロジェクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remote Desktop</source>
        <translation>リモート デスクトップ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clipboard</source>
        <translation>クリップボード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>About</source>
        <translation>バージョン情報</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional Features</source>
        <translation>オプション機能</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>For Developers</source>
        <translation>開発者向け</translation>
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
        <translation>Bluetooth とデバイス</translation>
    </message>
    <message>
        <location line="-8"/>
        <source>Devices</source>
        <translation>デバイス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Printers &amp; Scanners</source>
        <translation>プリンターとスキャナー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mobile Devices</source>
        <translation>モバイル デバイス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cameras</source>
        <translation>カメラ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mouse</source>
        <translation>マウス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Touchpad</source>
        <translation>タッチパッド</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pen &amp; Windows Ink</source>
        <translation>ペンと Windows Ink</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AutoPlay</source>
        <translation>自動再生</translation>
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
        <translation>ネットワークとインターネット</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Wi-Fi</source>
        <translation>Wi-Fi</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ethernet</source>
        <translation>イーサネット</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mobile Hotspot</source>
        <translation>モバイル ホットスポット</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Airplane Mode</source>
        <translation>機内モード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Proxy</source>
        <translation>プロキシ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dial-up</source>
        <translation>ダイヤルアップ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Advanced Network Settings</source>
        <translation>ネットワークの詳細設定</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Background</source>
        <translation>背景</translation>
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
        <translation>個人用設定</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Colors</source>
        <translation>色</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Themes</source>
        <translation>テーマ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lock Screen</source>
        <translation>ロック画面</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Touch Keyboard</source>
        <translation>タッチ キーボード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start</source>
        <translation>スタート</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Taskbar</source>
        <translation>タスク バー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fonts</source>
        <translation>フォント</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dynamic Lighting</source>
        <translation>動的ライティング</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Installed Apps</source>
        <translation>インストールされているアプリ</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Apps</source>
        <translation>アプリ</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Default Apps</source>
        <translation>既定のアプリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Offline Maps</source>
        <translation>オフライン マップ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Apps for Websites</source>
        <translation>Web サイト用アプリ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Video Playback</source>
        <translation>ビデオの再生</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Startup Apps</source>
        <translation>スタートアップ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Your Info</source>
        <translation>ユーザーの情報</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Accounts</source>
        <translation>アカウント</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Email &amp; Accounts</source>
        <translation>メールとアカウント</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sign-in Options</source>
        <translation>サインイン オプション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Access Work or School</source>
        <translation>職場または学校にアクセスする</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Family &amp; Other Users</source>
        <translation>家族とその他のユーザー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows Backup</source>
        <translation>Windows バックアップ</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Date &amp; Time</source>
        <translation>日付と時刻</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Time &amp; Language</source>
        <translation>時刻と言語</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Language &amp; Region</source>
        <translation>言語と地域</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Typing</source>
        <translation>入力</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Speech</source>
        <translation>音声認識</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Game Bar</source>
        <translation>Game Bar</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+1"/>
        <location line="+1"/>
        <source>Gaming</source>
        <translation>ゲーム</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Captures</source>
        <translation>キャプチャ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Game Mode</source>
        <translation>ゲーム モード</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Text Size</source>
        <translation>テキストのサイズ</translation>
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
        <translation>アクセシビリティ</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Visual Effects</source>
        <translation>視覚効果</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Magnifier</source>
        <translation>拡大鏡</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Color Filters</source>
        <translation>カラー フィルター</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Contrast Themes</source>
        <translation>コントラスト テーマ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Narrator</source>
        <translation>ナレーター</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Accessibility Audio</source>
        <translation>アクセシビリティ オーディオ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Captions</source>
        <translation>キャプション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Accessibility Keyboard</source>
        <translation>アクセシビリティ キーボード</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Accessibility Mouse</source>
        <translation>アクセシビリティ マウス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Eye Control</source>
        <translation>視線制御</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Windows Security</source>
        <translation>Windows セキュリティ</translation>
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
        <translation>プライバシーとセキュリティ</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Find My Device</source>
        <translation>デバイスの検索</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Privacy</source>
        <translation>プライバシー</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Location</source>
        <translation>位置情報</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Camera Access</source>
        <translation>カメラへのアクセス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Microphone Access</source>
        <translation>マイクへのアクセス</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activity History</source>
        <translation>アクティビティの履歴</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Diagnostics &amp; Feedback</source>
        <translation>診断とフィードバック</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search Permissions</source>
        <translation>検索アクセス許可</translation>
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
        <translation>更新の履歴</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Advanced Update Options</source>
        <translation>更新の詳細オプション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows Insider Program</source>
        <translation>Windows Insider Program</translation>
    </message>
</context>
<context>
    <name>WinSettingsPageRootItem</name>
    <message>
        <location line="+37"/>
        <source>System Settings</source>
        <translation>システム設定</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Settings</source>
        <translation>設定</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Name</source>
        <translation>名前</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Category</source>
        <translation>カテゴリ</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open %1 Settings</source>
        <translation>%1 設定を開く</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy URL</source>
        <translation>URL をコピー</translation>
    </message>
</context>
<context>
    <name>WinSettingsRootProvider</name>
    <message>
        <location line="+13"/>
        <source>Windows Settings</source>
        <translation>Windows 設定</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pages of the Windows Settings app.</source>
        <translation>Windows 設定アプリのページ。</translation>
    </message>
</context>
<context>
    <name>WindowManagementExtension</name>
    <message>
        <location filename="../src/builtins/wm/wm-extension.cpp" line="+56"/>
        <source>Window Management</source>
        <translation>ウィンドウ管理</translation>
    </message>
</context>
<context>
    <name>WindowsAppDatabase</name>
    <message>
        <location filename="../src/services/app-service/windows/win-app-database.cpp" line="+1125"/>
        <source>File Explorer</source>
        <translation>エクスプローラー</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Terminal</source>
        <translation>ターミナル</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Command Prompt</source>
        <translation>コマンド プロンプト</translation>
    </message>
</context>
<context>
    <name>WindowsApplication</name>
    <message>
        <location filename="../src/services/app-service/windows/win-app.hpp" line="+74"/>
        <source>%1: Run as Administrator</source>
        <translation>%1: 管理者として実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run as Administrator</source>
        <translation>管理者として実行</translation>
    </message>
</context>
<context>
    <name>WindowsGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/windows-global-shortcut-backend.cpp" line="+308"/>
        <source>unsupported or invalid trigger</source>
        <translation>未対応または無効なトリガーです</translation>
    </message>
</context>
<context>
    <name>WindowsUpdateInstaller</name>
    <message>
        <location filename="../src/services/update/windows-update-installer.cpp" line="+184"/>
        <source>This installation cannot update itself</source>
        <translation>このインストールでは自己アップデートできません</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>The update is not signed</source>
        <translation>アップデートに署名がありません</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Update signature verification failed (0x%1)</source>
        <translation>アップデートの署名検証に失敗しました (0x%1)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Update is signed by %1, expected %2</source>
        <translation>アップデートの署名者が %1 です（期待値: %2）</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Verifying update…</source>
        <translation>アップデートを検証中…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Update has no version information</source>
        <translation>アップデートにバージョン情報がありません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Update version mismatch: expected %1, found %2</source>
        <translation>アップデートのバージョンが一致しません: 期待値 %1、検出値 %2</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Starting installer…</source>
        <translation>インストーラーを起動中…</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Failed to start the installer</source>
        <translation>インストーラーの起動に失敗しました</translation>
    </message>
</context>
<context>
    <name>X11GlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/x11-global-shortcut-backend.cpp" line="+147"/>
        <source>This shortcut is already in use by another application</source>
        <translation>このショートカットは他のアプリケーションで既に使用されています</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Modifier-only shortcuts are not supported</source>
        <translation>修飾キーのみのショートカットはサポートされていません</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unsupported trigger key</source>
        <translation>未対応のトリガーキーです</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Trigger key is not present on this keyboard</source>
        <translation>トリガーキーがこのキーボードに存在しません</translation>
    </message>
</context>
<context>
    <name>X11Workspace</name>
    <message>
        <location filename="../src/services/window-manager/x11/x11-window-manager.cpp" line="+424"/>
        <source>Desktop %1</source>
        <translation>デスクトップ %1</translation>
    </message>
</context>
<context>
    <name>XdpFileChooser</name>
    <message>
        <location filename="../src/services/file-chooser/xdp-file-chooser/xdp-file-chooser.cpp" line="+48"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save as</source>
        <translation>名前を付けて保存</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select</source>
        <translation>選択</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select a directory</source>
        <translation>ディレクトリを選択</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select files</source>
        <translation>ファイルを選択</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Select a file</source>
        <translation>ファイルを選択</translation>
    </message>
</context>
<context>
    <name>XxHotkeyGlobalShortcutBackend</name>
    <message>
        <location filename="../src/services/global-shortcuts/xx-hotkey-global-shortcut-backend.cpp" line="+108"/>
        <source>Unsupported trigger key</source>
        <translation>未対応のトリガーキーです</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Compositor does not support global hotkeys</source>
        <translation>コンポジターがグローバルホットキーに対応していません</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Hotkey binding was lost</source>
        <translation>ホットキーの割り当てが失われました</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Compositor denied the bind. Try another key combination.</source>
        <translation>コンポジターが割り当てを拒否しました。別のキーの組み合わせをお試しください。</translation>
    </message>
</context>
<context>
    <name>browser-extension</name>
    <message>
        <location filename="../src/builtins/browser/browser-extension.cpp" line="-58"/>
        <source>No browser connected</source>
        <translation>ブラウザーが接続されていません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You need to connect at least one browser to vicinae using the browser extension in order to use this command.</source>
        <translation>このコマンドを使用するには、ブラウザー拡張機能を使って少なくとも 1 つのブラウザーを vicinae に接続する必要があります。</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open documentation</source>
        <translation>ドキュメントを開く</translation>
    </message>
</context>
<context>
    <name>clipboard-history-view-host</name>
    <message>
        <location filename="../src/builtins/clipboard/history/clipboard-history-view-host.cpp" line="-232"/>
        <source>Text</source>
        <translation>テキスト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Link</source>
        <translation>リンク</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Image</source>
        <translation>画像</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>File</source>
        <translation>ファイル</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown</source>
        <translation>不明</translation>
    </message>
</context>
<context>
    <name>emoji-categories</name>
    <message>
        <location filename="../src/builtins/vicinae/emoji-grid-model.cpp" line="-52"/>
        <source>Smileys &amp; Emotion</source>
        <translation>スマイリーと感情</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>People &amp; Body</source>
        <translation>人と体</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Animals &amp; Nature</source>
        <translation>動物と自然</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Food &amp; Drink</source>
        <translation>食べ物と飲み物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Travel &amp; Places</source>
        <translation>旅行と場所</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activities</source>
        <translation>アクティビティ</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Objects</source>
        <translation>物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>記号</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Flags</source>
        <translation>旗</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Math</source>
        <translation>数学記号</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arrows</source>
        <translation>矢印</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Currency</source>
        <translation>通貨</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Punctuation</source>
        <translation>句読点・約物</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shapes</source>
        <translation>図形</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Misc Symbols</source>
        <translation>その他の記号</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Greek</source>
        <translation>ギリシャ文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Number Forms</source>
        <translation>数字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fancy Letters</source>
        <translation>装飾文字</translation>
    </message>
</context>
<context>
    <name>emoji-grid-model</name>
    <message>
        <location line="+131"/>
        <source>Copy</source>
        <translation>コピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy name</source>
        <translation>名前をコピー</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy unicode codepoint</source>
        <translation>Unicode コードポイントをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy category</source>
        <translation>カテゴリをコピー</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Skin tones</source>
        <translation>肌の色</translation>
    </message>
</context>
<context>
    <name>file-list-item</name>
    <message>
        <location filename="../src/utils/file-list-item.hpp" line="+100"/>
        <source>Copy file</source>
        <translation>ファイルをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy file path</source>
        <translation>ファイルパスをコピー</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy file name</source>
        <translation>ファイル名をコピー</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Copy mime type</source>
        <translation>MIME タイプをコピー</translation>
    </message>
</context>
<context>
    <name>font-categories</name>
    <message>
        <location filename="../src/services/font-service/font-service.cpp" line="+142"/>
        <source>Latin</source>
        <translation>ラテン文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cyrillic</source>
        <translation>キリル文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Greek</source>
        <translation>ギリシャ文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Monospace</source>
        <translation>等幅</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Emoji</source>
        <translation>絵文字</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Japanese</source>
        <translation>日本語</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Korean</source>
        <translation>韓国語</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Simplified Chinese</source>
        <translation>簡体字中国語</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Traditional Chinese</source>
        <translation>繁体字中国語</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arabic</source>
        <translation>アラビア文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hebrew</source>
        <translation>ヘブライ文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Thai</source>
        <translation>タイ文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lao</source>
        <translation>ラオ文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Devanagari</source>
        <translation>デーヴァナーガリー文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bengali</source>
        <translation>ベンガル文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Gurmukhi</source>
        <translation>グルムキー文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Gujarati</source>
        <translation>グジャラーティー文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tamil</source>
        <translation>タミル文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Telugu</source>
        <translation>テルグ文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Kannada</source>
        <translation>カンナダ文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Malayalam</source>
        <translation>マラヤーラム文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Sinhala</source>
        <translation>シンハラ文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Armenian</source>
        <translation>アルメニア文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Georgian</source>
        <translation>ジョージア文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Thaana</source>
        <translation>ターナ文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tibetan</source>
        <translation>チベット文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Myanmar</source>
        <translation>ミャンマー文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Khmer</source>
        <translation>クメール文字</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Syriac</source>
        <translation>シリア文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ogham</source>
        <translation>オガム文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Runic</source>
        <translation>ルーン文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>N&apos;Ko</source>
        <translation>ンコ文字</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>記号</translation>
    </message>
</context>
<context>
    <name>font-grid-model</name>
    <message>
        <location filename="../src/builtins/font/font-grid-model.cpp" line="+26"/>
        <source>Copy font family</source>
        <translation>フォントファミリーをコピー</translation>
    </message>
</context>
<context>
    <name>keybind-manager</name>
    <message>
        <location filename="../src/internal/keyboard/keybind-manager.cpp" line="+9"/>
        <source>Toggle action panel</source>
        <translation>アクションパネルを切り替え</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle the action panel to access and filter through the list of available actions for the currently selected item</source>
        <translation>アクションパネルを切り替えて、選択中の項目で利用可能なアクション一覧の表示・絞り込みを行います</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open Search Filter</source>
        <translation>検索フィルターを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the search filter selector if present</source>
        <translation>利用可能な場合に検索フィルターセレクターを開きます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open settings window</source>
        <translation>設定ウィンドウを開く</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open this settings window from the launcher window</source>
        <translation>ランチャーウィンドウからこの設定ウィンドウを開きます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Open Action</source>
        <translation>汎用開くアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can open the selected item</source>
        <translation>選択した項目を開けるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Copy Action</source>
        <translation>汎用コピーアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can copy the selected item</source>
        <translation>選択した項目をコピーできるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Name Action</source>
        <translation>名前をコピーアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can copy the name of the selected item</source>
        <translation>選択した項目の名前をコピーできるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Path Action</source>
        <translation>パスをコピーアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can copy the path of the selected item</source>
        <translation>選択した項目のパスをコピーできるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Save Action</source>
        <translation>保存アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can save the selected item</source>
        <translation>選択した項目を保存できるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Duplicate Action</source>
        <translation>複製アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can duplicate the selected item</source>
        <translation>選択した項目を複製できるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic New Action</source>
        <translation>汎用新規作成アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that create something</source>
        <translation>項目を作成するアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Move Up Action</source>
        <translation>汎用上へ移動アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can move up the selected item. This does not affect list navigation controls.</source>
        <translation>選択した項目を上に移動できるアクションで使用できます。リストのナビゲーション操作には影響しません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Move Down Action</source>
        <translation>汎用下へ移動アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can move down the selected item. This does not affect list navigation controls.</source>
        <translation>選択した項目を下に移動できるアクションで使用できます。リストのナビゲーション操作には影響しません。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Refresh Action</source>
        <translation>汎用更新アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can refresh the selected item</source>
        <translation>選択した項目を更新できるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generic Pin Action</source>
        <translation>汎用ピン留めアクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can pin the selected item</source>
        <translation>選択した項目をピン留めできるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove Action</source>
        <translation>削除アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can remove the selected item. This is normally used for small, not too impactful removals.</source>
        <translation>選択した項目を削除できるアクションで使用できます。通常、影響の小さい削除に使用されます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Dangerous Remove Action</source>
        <translation>危険な削除アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that perform an impactful removal, generally accompanied by a confirmation dialog.</source>
        <translation>影響の大きい削除（通常は確認ダイアログを伴うもの）を行うアクションで使用できます。</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit Action</source>
        <translation>編集アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can edit the currently selected item</source>
        <translation>現在選択中の項目を編集できるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Edit Secondary Action</source>
        <translation>副次的な編集アクション</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Can be used by actions that can edit a secondary characteristic of the currently selected item</source>
        <translation>現在選択中の項目の副次的な属性を編集できるアクションで使用できます</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run as Administrator</source>
        <translation>管理者として実行</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Runs the application with elevated privileges</source>
        <translation>昇格された権限でアプリケーションを実行します</translation>
    </message>
</context>
<context>
    <name>macos-update-installer</name>
    <message>
        <location filename="../src/services/update/macos-update-installer.mm" line="-183"/>
        <source>Update image contains more than one app</source>
        <translation>アップデートイメージに複数のアプリが含まれています</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Failed to list update image: %1</source>
        <translation>アップデートイメージの一覧取得に失敗しました: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No app found in update image</source>
        <translation>アップデートイメージ内にアプリが見つかりません</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Failed to read the update&apos;s code signature</source>
        <translation>アップデートのコード署名の読み取りに失敗しました</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Failed to build the signature requirement</source>
        <translation>署名要件の構築に失敗しました</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Update signature verification failed (%1)</source>
        <translation>アップデートの署名検証に失敗しました (%1)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Update has no CFBundleShortVersionString</source>
        <translation>アップデートに CFBundleShortVersionString がありません</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Update version mismatch: expected %1, found %2</source>
        <translation>アップデートのバージョンが一致しません: 期待値 %1、検出値 %2</translation>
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
        <translation>実行中のメディアプレーヤーがありません</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No media player matches &quot;%1&quot;</source>
        <translation>「%1」に一致するメディアプレーヤーがありません</translation>
    </message>
    <message>
        <location line="+129"/>
        <source>Volume %1%</source>
        <translation>音量 %1%</translation>
    </message>
</context>
<context>
    <name>shortcut-conflict</name>
    <message>
        <location filename="../src/ui/settings/shortcut-conflict.cpp" line="+10"/>
        <source>Modifier required</source>
        <translation>修飾キーが必要です</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+5"/>
        <source>Already bound to &quot;%1&quot;</source>
        <translation>既に「%1」に割り当てられています</translation>
    </message>
</context>
<context>
    <name>utils</name>
    <message>
        <location filename="../src/utils/utils.cpp" line="+88"/>
        <source>0 bytes</source>
        <translation>0 バイト</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>bytes</source>
        <translation>バイト</translation>
    </message>
</context>
<context>
    <name>virtual-desktops</name>
    <message>
        <location filename="../src/services/window-manager/windows/virtual-desktops.cpp" line="+67"/>
        <source>Desktop %1</source>
        <translation>デスクトップ %1</translation>
    </message>
</context>
</TS>
