# 03 — Синтезатор внутри: OpenVALive CORE и как всё связано

Этот репозиторий содержит **половину OpenVALive, относящуюся к SMK-37**. Синтезатор, Live Core и экраны приложения —
это [OpenVALive CORE](https://github.com/Tom-Rfid/OpenVALive_CORE) (MIT), включённый сюда как git-подмодуль в `va/`.
То же приложение работает на FM-1 ([OpenVALive_FM-1](https://github.com/Tom-Rfid/OpenVALive_FM-1)). Эта страница —
короткая версия; полная — в OpenVALive CORE
([архитектура](https://github.com/Tom-Rfid/OpenVALive_CORE/blob/dev/docs/_EN/03-architecture.md)).

## Слои

```
 железо SMK-37      37 клавиш, 16 RGB-пэдов с давлением, 4 фейдера, колёса, педаль, энкодеры, экран, MIDI OUT, флеш
      │
 SDK M-VAVE         smk37_open (GPL-3.0 + исключение для линковки, бинарная библиотека): запуск, USB, обновление, флеш, RTOS
      │                                                                      ── этот репозиторий: targets/smk37/
 board/             сканер M-VAVE (без изменений), panel_ols.c (события, экран, RGB), audio_ols.c (прерывание)
 smk37_app.c        платформа, которую ждёт приложение (API plat.h из fm1-base) + добавки SMK-37 + include приложения
 app.h              имя, заставка, APP_TOUCH, APP_OVERLOAD, проверки хоста; включает va/app/openvalive_app.h
      │                                                                      ── подмодуль: va/ (MIT)
 va/app             инструмент: страницы, слои, MAP CONTROL, SOUND EDIT, сохранение, MIDI   (один блок, -Oz)
 va/core/live       Live Core: часы, 4 дорожки, REC, CAPTURE, отмена, сцены, Morph, Creative Engine
 va/core/engines    VA (2 осциллятора + суб + шум, фильтр, 2 огибающие, 2 LFO, матрица модуляции, FX) · DRUM (семейство 808)
 va/core/dsp        PolyBLEP, ZDF SVF, ADSR, LFO, дилей, хорус, фейзер    (va/app/ols_dsp.c, -O2)
```

## Одна нота: от клавиши до динамика

| Шаг | Где | Когда |
|---|---|---|
| 1. Сканер M-VAVE читает клавишу и её velocity из заводской калибровки (только чтение) | `board/scan.c` (M-VAVE) | прерывание сканирования |
| 2. `panel_ols.c` передаёт событие дальше; `smk37_app.c` отображает его: нота, пэд, фейдер, слот слоя… | `board/panel_ols.c`, `smk37_app.c` | задача управления |
| 3. Приложение кладёт `ols_event_t` в очередь без блокировок (интерфейс никогда не трогает движок) | `va/app/src/app_events.c` | задача управления |
| 4. Аудиопрерывание просит у рендера приложения 128 фреймов | `board/audio_ols.c` → `va/app/src/app_audio.c` | каждые 2,9 мс |
| 5. Live Core играет лупы с точностью до сэмпла и посылает ноты четырём движкам | `va/core/live/live.c` | внутри рендера |
| 6. Каждый движок рендерит; модуляция и дорогая математика — каждые 32 сэмпла | `va/core/engines/va/` | внутри рендера |
| 7. Выход — int32 Q23 стерео, сведённый с USB-аудио; MIDI уходит ещё и через TRS-разъём (T-8) | `board/audio_ols.c` | внутри рендера |

## Что добавляет SMK-37

| Что | Где |
|---|---|
| Пэды PERFORM / PLAY, фейдеры (уровни, макросы, USER), колёса, педаль, MASTER, кнопка Bluetooth = TAP / MAP CONTROL | `smk37_app.c` |
| Два хука в общее приложение: `APP_KEY_LAYER(k)` (пэды как клавиши слоя), `APP_MAP_SLOTS 10` (фейдеры и колёса в MAP CONTROL) | `smk37_app.c`, до include приложения |
| Хранилище: 5 объектов, по 2 копии с CRC, в слотах проектов Open (никогда калибровка, никогда спаривание) | `smk37_app.c` |
| Пакет для каждой модели (`SMK-37 Elite_037` / `Pro_037`), байт в байт как `Package.cs` от M-VAVE | `build.py` |

## Как менять синтезатор

Изменение звука, Live Core или экранов делается **в OpenVALive CORE**, проверяется там (и на FM-1), а затем этот
репозиторий двигает свой пин:

```bash
sh scripts/va.sh status            # какая версия закреплена
sh scripts/va.sh update            # va/ на последний dev    (или: use v0.4.0 · use <commit> — вернуться назад)
FM1_BASE=~/fm1-base SMK37_OPEN=~/smk37_open sh tests/run_tests.sh
git add va && git commit -m "va: v0.4.0"
```

Windows: `.\scripts\va.ps1 status | update | use v0.4.0 | reset`. Правила: [18](18-pravila-git-i-publikaciya.md).
