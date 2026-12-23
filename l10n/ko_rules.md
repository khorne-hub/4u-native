# Korean translation rules for the app's menus

These are the texts of the settings menu (F1) and its helpers in a fan-made port of Monster Hunter 4 Ultimate / 4G
that runs on Windows PCs and Android phones. The reader is a Korean player of the official Korean release of
Monster Hunter 4G. Translate English into natural Korean as a native speaker would write a game's option menu.

## File format

- Input: one text per line, `id<TAB>english` (short file: `id<TAB>english<TAB>spanish`; the Spanish is the app's own
  translation, given only to show the meaning of a short English word).
- Output: one line per input line, in the same order, `id<TAB>korean`. Every id must appear exactly once. No header,
  no blank lines, no quotes around the text, no commentary.
- In both files a line break inside a text is written as the two characters `\n`, a tab as `\t`, a backslash as `\\`.
  Keep each `\n` where the English has one.

## Must stay exactly as in the English

- printf marks: `%d`, `%s`, `%.2f`, `%i`, `%u`, `%%` and the like. Same marks, same count, **same order** (the program
  fills them in by position). Reword the Korean sentence so the order can stay. `%%` is a literal percent sign.
- Leading and trailing spaces, a trailing `: `, `...`, `  -  ` separators, the middle dot `·`, the arrow `›`, brackets.
  A text that is a fragment (starts or ends with a space, or starts lower-case mid-sentence) is glued to other pieces
  by the program: translate it as a fragment that still reads well when glued in the same order.
- Button and key names: A, B, X, Y, L, R, ZL, ZR, START, SELECT, L3, R3, F1, F2, F11, Esc, Enter, Tab, Ctrl, Alt, Shift.
- Names of products, people and files: Discord, GitHub, Azahar, Citra, Checkpoint, Vulkan, Turnip, FSR, SGSR, HDR, HUD,
  DLC, FPS, GPU, CPU, IP, Nostr, Heavenfall, khorne-hub, jM5557, popzol, BlitzWOLF, file names such as `mh4u.ini`,
  folder names such as `save_backups`, option values such as `match`.
- A text that is not something a player reads (a single identifier, a code, a row of keyboard letters): copy unchanged.
- "English" and "Español" as language names: copy unchanged.

## Style

- Labels, buttons, titles and list choices: short noun phrases without a final period. "Save" → "저장",
  "Show the touch controls" → "터치 조작 표시", "Check now" → "지금 확인".
- Explanations and messages (full sentences): 합니다체, as the official Korean game writes ("~합니다", "~됩니다",
  "~하십시오" for instructions). Keep them compact; do not add information; do not drop any.
- The English is terse and idiomatic ("The game's own", "as the game does", "Off: ..."). Translate the meaning, not
  word for word. "Off: the game's speed." → "끔: 게임 원래 속도입니다."
- An option's states inside explanations: On → "켬", Off → "끔". "On by default" → "기본값은 켬".
- When an explanation names a menu item or a choice, use that item's Korean label exactly as in the glossary below
  (and, when you are given `ko_short.tsv`, exactly as it is translated there).
- The English source was written for a phone and the program swaps a few words on a PC. Write Korean that fits both:
  "phone" → "기기", "tap"/"a tap" → "누르기"/"누르면", "Wi-Fi" → "네트워크". Never leave the words "phone", "tap" or
  "Wi-Fi" in Latin letters in the Korean text.
- Numbers, units and symbols stay (60 FPS, 100 %, x2.00, 16:9). Write "%" as in the English (`%%` stays `%%`).
- No emoji. No Markdown.

## Glossary (use these words)

| English | Korean |
|---|---|
| SETTINGS / Settings | 설정 |
| Controls | 조작 |
| Graphics & Audio | 그래픽과 사운드 |
| Gameplay | 게임 플레이 |
| Multiplayer | 멀티플레이 |
| Mods & Cheats | 모드와 치트 |
| System | 시스템 |
| Credits & Licenses | 크레딧과 라이선스 |
| On / Off | 켬 / 끔 |
| Save / Saved | 저장 / 저장됨 |
| Reset | 초기화 |
| Back / Cancel / Close | 뒤로 / 취소 / 닫기 |
| Restart | 다시 시작 |
| Exit game | 게임 종료 |
| Help | 도움말 |
| touch controls | 터치 조작 |
| touch screen (the 3DS's bottom screen) | 터치 화면 |
| main screen, top screen | 메인 화면, 위 화면 |
| Single-screen mode | 한 화면 모드 |
| Customize controls and HUD | 조작과 HUD 배치 |
| Control profiles / profile | 조작 프로필 / 프로필 |
| Buttons on the screen | 화면 버튼 |
| Combined buttons | 조합 버튼 |
| Item wheel | 아이템 휠 |
| item bar | 아이템 바 |
| pouch, Item Pouch | 아이템 주머니 |
| item box | 아이템 BOX |
| equipment box | 장비 BOX |
| Gathering Hall | 집회소 |
| Caravan quests | 캐러밴 퀘스트 |
| Guild quests | 집회소 퀘스트 |
| quest / event quest | 퀘스트 / 이벤트 퀘스트 |
| hunt, hunting | 사냥 |
| hunter | 헌터 |
| monster / large monster / small monster | 몬스터 / 대형 몬스터 / 소형 몬스터 |
| Palico | 아이루 |
| Smithy | 대장간 |
| weapon tree | 무기 트리 |
| sharpness | 예리도 |
| affinity / critical hit | 회심률 / 회심 (the Korean game's own words) |
| sharpen | 연마 |
| sheathe / draw (the weapon) | 무기 넣기 / 무기 꺼내기 |
| evade, dodge, roll | 회피 |
| guard | 가드 |
| run, dash | 달리기 |
| walk | 걷기 |
| kick | 킥 |
| gather / carve / mine | 채집 / 갈무리 / 채굴 |
| supply box | 보급 상자 |
| rewards | 보상 |
| target camera | 타깃 카메라 |
| lock-on | 록온 |
| Guild Card | 길드 카드 |
| Gestures | 제스처 |
| town, village | 마을 |
| room / hub | 방 / 허브 |
| host / join | 호스트 / 참가 |
| nickname / password | 닉네임 / 비밀번호 |
| friend / chat | 친구 / 채팅 |
| mod / code mod / cheat | 모드 / 코드 모드 / 치트 |
| texture pack | 텍스처 팩 |
| save (a game save) | 세이브 |
| import / export / backup | 가져오기 / 내보내기 / 백업 |
| game folder / game files | 게임 폴더 / 게임 파일 |
| game code / code library | 게임 코드 / 코드 라이브러리 |
| update (of the app) | 업데이트 |
| frame rate / frame rate limit | 프레임 레이트 / 프레임 레이트 제한 |
| frame generation | 프레임 생성 |
| resolution / 3D resolution | 해상도 / 3D 해상도 |
| anti-aliasing | 안티앨리어싱 |
| shadows | 그림자 |
| bloom / motion blur / depth of field | 블룸 / 모션 블러 / 피사계 심도 |
| screen filters | 화면 필터 |
| widescreen | 와이드 화면 |
| full screen / window / borderless | 전체 화면 / 창 / 테두리 없는 창 |
| Low-end mode / Toaster / Brick | 저사양 모드 / 토스터 / 벽돌 |
| controller | 컨트롤러 |
| keyboard and mouse | 키보드와 마우스 |
| Keybinds | 키 설정 |
| stick / left stick / right stick | 스틱 / 왼쪽 스틱 / 오른쪽 스틱 |
| D-pad | 십자키 |
| gyro | 자이로 |
| vibration | 진동 |
| dead zone / sensitivity | 데드 존 / 감도 |
| Language / Theme | 언어 / 테마 |
| Phone's (language choice: the system's language) | 시스템 언어 |
| notice, notices | 알림 |
| Monster health bars | 몬스터 체력바 |
| Damage numbers | 대미지 숫자 |
| map | 지도 |
| brightness / contrast / saturation | 밝기 / 대비 / 채도 |
| hue / temperature / tint / vignette | 색조 / 색온도 / 틴트 / 비네트 |
| opacity / size / position | 불투명도 / 크기 / 위치 |
| layout | 배치 |
| driver (GPU driver) | 드라이버 |
| shader cache | 셰이더 캐시 |
| log | 로그 |
