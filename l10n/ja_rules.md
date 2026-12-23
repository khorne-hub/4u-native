# Japanese translation rules for the app's menus

These are the texts of the settings menu (F1) and its helpers in a fan-made port of Monster Hunter 4 Ultimate / 4G
that runs on Windows PCs and Android phones. The reader is a Japanese player of the Japanese release, モンスターハンター4G.
Translate English into natural Japanese as a native speaker would write a game's option menu, and use the game's own
words where it has them (the glossary's were checked against the Japanese game's menus).

## File format

- Input: one text per line, `id<TAB>english` (short file: `id<TAB>english<TAB>spanish`; the Spanish is the app's own
  translation, given only to show the meaning of a short English word).
- Output: one line per input line, in the same order, `id<TAB>japanese`. Every id must appear exactly once. No header,
  no blank lines, no quotes around the text, no commentary. UTF-8 without BOM, LF line ends.
- In both files a line break inside a text is written as the two characters `\n`, a tab as `\t`, a backslash as `\\`.
  Keep each `\n` where the English has one.

## Must stay exactly as in the English

- printf marks: `%d`, `%s`, `%.2f`, `%i`, `%u`, `%%` and the like. Same marks, same count, **same order** (the program
  fills them in by position). Reword the Japanese sentence so the order can stay. `%%` is a literal percent sign.
- Leading and trailing spaces, a trailing `: `, `...`, `  -  ` separators, the middle dot `·`, the arrow `›`, brackets.
  A text that is a fragment (starts or ends with a space, or starts lower-case mid-sentence) is glued to other pieces
  by the program: translate it as a fragment that still reads well when glued in the same order.
- Button and key names: A, B, X, Y, L, R, ZL, ZR, START, SELECT, L3, R3, F1, F2, F11, Esc, Enter, Tab, Ctrl, Alt, Shift
  (half-width).
- Names of products, people and files: Discord, GitHub, Azahar, Citra, Checkpoint, Vulkan, Turnip, FSR, SGSR, HDR, HUD,
  DLC, FPS, GPU, CPU, IP, Nostr, Heavenfall, khorne-hub, jM5557, popzol, BlitzWOLF, file names such as `mh4u.ini`,
  folder names such as `save_backups`, option values such as `match`.
- A text that is not something a player reads (a single identifier, a code, a row of keyboard letters): copy unchanged.
- "English" and "Español" as language names: copy unchanged.

## Style

- Labels, buttons, titles and list choices: short noun phrases without a final 。. "Save" → "保存",
  "Show the touch controls" → "タッチ操作の表示", "Check now" → "今すぐ確認".
- Explanations and messages (full sentences): です・ます, ending in 。, as the Japanese game writes ("〜します。",
  "〜してください。"). Keep them compact; do not add information; do not drop any.
- The English is terse and idiomatic ("The game's own", "as the game does", "Off: ..."). Translate the meaning, not
  word for word. "Off: the game's speed." → "OFF: ゲーム本来の速度です。"
- On / Off, as choices and inside explanations: "ON" / "OFF" (half-width). "On by default" → "初期設定はON".
- When an explanation names a menu item or a choice, use that item's Japanese label exactly as in the glossary below
  (and, when you are given `ja_short.tsv`, exactly as it is translated there), in 「」 where that reads better.
- The English source was written for a phone and the program swaps a few words on a PC. Write Japanese that fits both:
  "phone" → "端末", "tap"/"a tap" → "押す"/"押すと", "Wi-Fi" → "ネットワーク". Never leave the words "phone", "tap" or
  "Wi-Fi" in Latin letters in the Japanese text.
- Japanese punctuation: 、 。 「 」 （ ）. A colon stays the half-width `: ` as in the English. No spaces between Japanese and
  Latin words or numbers, except where the English has a fragment's own edge space.
- Numbers, units and symbols stay, half-width (60 FPS, 100 %, x2.00, 16:9). Write "%" as in the English (`%%` stays `%%`).
- Katakana words keep their long mark: コントローラー, フィルター, ドライバー, サーバー, ユーザー, エミュレーター, フォルダー.
- No emoji. No Markdown. No half-width katakana.

## Glossary (use these words)

| English | Japanese |
|---|---|
| SETTINGS / Settings | 設定 |
| Controls | 操作 |
| Graphics & Audio | グラフィックとサウンド |
| Gameplay | ゲームプレイ |
| Multiplayer | マルチプレイ |
| Mods & Cheats | MODとチート |
| System | システム |
| Credits & Licenses | クレジットとライセンス |
| On / Off | ON / OFF |
| Save / Saved (the settings) | 保存 / 保存しました |
| Reset | 初期設定に戻す (a button: リセット) |
| Back / Cancel / Close / Confirm | 戻る / キャンセル / 閉じる / 決定 |
| Restart | 再起動 |
| Exit game | ゲームを終了 |
| Help | ヘルプ |
| touch controls | タッチ操作 |
| touch screen (the 3DS's bottom screen) | 下画面 |
| main screen, top screen | メイン画面 / 上画面 |
| Single-screen mode | 1画面モード |
| Customize controls and HUD | 操作とHUDの配置 |
| Control profiles / profile | 操作プロファイル / プロファイル |
| Buttons on the screen | 画面のボタン |
| Combined buttons | 複合ボタン |
| Item wheel | アイテムホイール |
| item bar | アイテムウィンドウ |
| pouch, Item Pouch | アイテムポーチ |
| item box | アイテムBOX |
| equipment box | 装備BOX |
| Gathering Hall | 集会所 |
| Caravan quests | 旅団クエスト |
| Guild quests (the hall's) | 集会所クエスト |
| quest / event quest | クエスト / イベントクエスト |
| Expedition | 探索 |
| subquest | サブターゲット |
| hunt, hunting | 狩猟 |
| hunter | ハンター |
| monster / large monster / small monster | モンスター / 大型モンスター / 小型モンスター |
| Palico | オトモ |
| Smithy | 加工屋 |
| weapon tree | 武器ツリー |
| sharpness | 斬れ味 |
| affinity / critical hit | 会心率 / 会心の一撃 |
| sharpen / whetstone | 研ぐ / 砥石 |
| sheathe / draw (the weapon) | 納刀 / 抜刀 |
| evade, dodge, roll | 回避 |
| guard | ガード |
| run, dash | ダッシュ |
| walk | 歩き |
| kick | キック |
| gather / carve / mine | 採取 / 剥ぎ取り / 採掘 |
| supply box | 支給品BOX |
| rewards | 報酬 |
| target camera | ターゲットカメラ |
| lock-on | ロックオン |
| Guild Card | ギルドカード |
| Gestures | アクション |
| town, village | 拠点 |
| room / hub | 部屋 / ハブ |
| host / join | ホスト / 参加 |
| nickname / password | ニックネーム / パスワード |
| friend / chat | フレンド / チャット |
| mod / code mod / cheat | MOD / コードMOD / チート |
| texture pack | テクスチャパック |
| save (a game save) | セーブデータ |
| import / export / backup | 取り込み / 書き出し / バックアップ |
| game folder / game files | ゲームフォルダー / ゲームファイル |
| game code / code library | ゲームコード / コードライブラリ |
| update (of the app) | 更新 |
| frame rate / frame rate limit | フレームレート / フレームレート上限 |
| frame generation | フレーム生成 |
| resolution / 3D resolution | 解像度 / 3D解像度 |
| anti-aliasing | アンチエイリアス |
| shadows | 影 |
| bloom / motion blur / depth of field | ブルーム / モーションブラー / 被写界深度 |
| screen filters | 画面フィルター |
| widescreen | ワイド画面 |
| full screen / window / borderless | フルスクリーン / ウィンドウ / 枠なしウィンドウ |
| Low-end mode / Toaster / Brick | 低スペックモード / トースター / レンガ |
| controller | コントローラー |
| keyboard and mouse | キーボードとマウス |
| Keybinds | キー割り当て |
| stick / left stick / right stick | スティック / 左スティック / 右スティック |
| Circle Pad / Circle Pad Pro | スライドパッド / 拡張スライドパッド |
| D-pad | 十字ボタン |
| gyro | ジャイロ |
| vibration | 振動 |
| dead zone / sensitivity | デッドゾーン / 感度 |
| Language / Theme | 言語 / テーマ |
| Phone's (language choice: the system's language) | システムの言語 |
| notice, notices | お知らせ |
| Monster health bars | モンスターの体力バー |
| Damage numbers | ダメージ表示 |
| map | マップ |
| brightness / contrast / saturation | 明るさ / コントラスト / 彩度 |
| hue / temperature / tint / vignette | 色相 / 色温度 / 色合い / ビネット |
| opacity / size / position | 不透明度 / サイズ / 位置 |
| layout | 配置 |
| driver (GPU driver) | ドライバー |
| shader cache | シェーダーキャッシュ |
| log | ログ |
| stamina / health | スタミナ / 体力 |
| Frenzy | 狂竜ウイルス |
| Arena | 闘技大会 |
| Hide the helmet | 頭装備を非表示 |
| 1st player's / default | 初期設定 |
