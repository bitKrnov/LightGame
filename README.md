# 🕹️ LightGame – 1D LED Arcade na Arduinu

**LightGame** je elektronická 1D hra postavená na mikrokontroléru Arduino Nano, adresovatelném RGB LED pásku WS2812B (54 LED) a 3 barevných tlačítkách (volitelně s podsvícením). Projekt nabízí 9 herních režimů od postřehových her přes paměťovky až po duely pro dva hráče s bezpečným napájením z USB-C portu nebo běžné 5V nabíječky.

---

## ⚡ Hlavní vlastnosti

* **9 integrovaných her:** Klasická střelnice, míchání barev, reflexní ping-pong, paměťovka (Simon Says), vyhýbačka, časovaná bomba, duely rychlosti, rytmická hra a přetahovaná pro 2 hráče.
* **Podpora podsvícených i běžných tlačítek:** Makro `HAS_BUTTON_LEDS` v kódu umožní snadno přepínat mezi tlačítky s podsvícením (piny 10–12) a standardními tlačítky bez podsvícení.
* **Vizuální Menu & Odpočet:** Výběr hry tlačítky s vizuální indikací přímo na LED pásku.
* **Bezpečné napájení z USB:** Power management omezuje proudový odběr nejvýše na $500\,\text{mA}$.

---

## 🛠️ Hardwarové požadavky

| Součástka | Specifikace / Popis | Počet |
| :--- | :--- | :---: |
| **Mikrokontrolér** | Arduino Nano (ATmega328P) | 1 ks |
| **LED pásek** | WS2812B / 5V / 60 LED/m (délka 54 LED) | 1 ks |
| **Tlačítka** | Barevná tlačítka (Červené, Zelené, Modré) – s podsvícením nebo bez | 3 ks |
| **Rezistor** | $330\,\Omega$ až $470\,\Omega$ (ochrana datového pinu) | 1 ks |
| **Kondenzátor** | Elektrolytický $1000\,\mu\text{F} / 6.3\text{V}+$ (filtrace napájení) | 1 ks |
| **Napájení** | USB-C kabel + 5V USB zdroj / port (min. 0,5 A) | 1 ks |

---

## 📐 Schéma zapojení

```text
               +-------------------+
               |   Arduino Nano    |
               |                   |
 USB 5V ------>| 5V                |
 GND ----------| GND               |
               |                   |
               |  D2 (Pull-Up) <---|---- [Tlačítko ČERVENÉ] ---- GND
               |  D3 (Pull-Up) <---|---- [Tlačítko ZELENÉ]  ---- GND
               |  D4 (Pull-Up) <---|---- [Tlačítko MODRÉ]   ---- GND
               |                   |
               |  D10 (LED R)* --->|---- [Podsvícení ČERVENÉ] --- GND
               |  D11 (LED G)* --->|---- [Podsvícení ZELENÉ]  --- GND
               |  D12 (LED B)* --->|---- [Podsvícení MODRÉ]   --- GND
               |                   |
               |  D6 (Data) ------[ 330Ω Rezistor ]----> WS2812B DIN
               +-------------------+
               * Pouze při HAS_BUTTON_LEDS = true (doporučeny předřadné rezistory dle LED)

 Napájecí větev:
  5V  --------------------------------------------------+---> WS2812B VCC
                                                        |
 GND ---------------------------------------------------+---> WS2812B GND
                                                        |
                                            [ 1000µF Kondenzátor ]
```

---

## 💻 Instalace a zprovoznění

### 1. Požadavky na software
* [Arduino IDE](https://www.arduino.cc/en/software) (verze 1.8.x nebo 2.x)
* Knihovna **FastLED** (dostupná přímo ve správci knihoven)

### 2. Konfigurace a nahrání kódu
1. Otevři **Arduino IDE**.
2. Nainstaluj knihovnu FastLED: `Nástroje -> Spravovat knihovny...` (Ctrl+Shift+I) a vyhledej **FastLED**.
3. Otevři soubor `LightGame.ino` z tohoto repozitáře.
4. V horní části souboru nastav `#define HAS_BUTTON_LEDS true` pro podsvícená tlačítka na pinech `10–12`, nebo `false` pro běžná tlačítka bez podsvícení.
5. Připoj desku Arduino Nano přes USB kabel, zvol `Arduino Nano` (případně procesor `ATmega328P (Old Bootloader)`) a správný port (COM).
6. Klikni na **Nahrát** (Upload).

---

## 🎮 Seznam her a ovládání

### Ovládání v Menu
* **Červené tlačítko:** Posun na předchozí hru
* **Zelené tlačítko:** Posun na následující hru
* **Modré tlačítko:** Potvrzení výběru hry

---

### Přehled jednotlivých her

1. **Střelnice (Target Shooter):** Z konce pásku se k vám blíží barevné terče. Stisknutím tlačítka odpovídající barvy vystřelíte projektil a terč sestřelíte.
2. **Míchání barev (Color Mixer):** Pokročilá varianta střelnice. Vyžaduje stisknutí 2 tlačítek naráz pro sestřelení složených barev (např. Červená + Zelená = Žlutá).
3. **Reflexní Ping-Pong:** Odrážejte kuličku v odrazové zóně (první LED od hráče) stisknutím tlačítka barvy letící kuličky; při odrazu na vzdáleném konci pásku mění kulička barvu.
4. **Paměťovka (Simon Says):** Začíná pomalejším přehráváním barev (bez úvodního zeleného záblesku po odpočtu) a postupně zrychluje. Zapamatujte si sekvenci a zopakujte ji.
5. **Laserový Běh (Dodger):** Měňte barvu svého štítu stiskem tlačítek tak, aby odpovídala barvě přijíždějící překážky. Překážka se pohybuje plynule dál i při drženém tlačítku.
6. **Časovaná Bomba (Defuse):** Zastavte rozrůstající se červenou zónu stiskem správného tlačítka v okolí cílové diody. Úspěch posune čáru zpět a přičte bod, minutí posune čáru dopředu a zrychlí postup.
7. **Rychloprst (Speed Duel):** Hraje se na více kol s časovým limitem na reakci (`2000 ms`), během něhož se zkracuje světelný pruh. Rychlejší správný stisk přinese více bodů a posune vás do dalšího kola.
8. **Barevný Rytmus (1D Guitar Hero):** Hra začíná pomaleji a s širší bílou chytací zónou (10 LED). S rostoucím skóre se tóny zrychlují a chytací zóna se postupně zmenšuje až na 3 LED.
9. **Přetahovaná (Tug of War - 2 Hráči):** Souboj pro 2 hráče na jednom pásku. Hráč 1 (Červené tlačítko) a Hráč 2 (Modré tlačítko) soupeří v rychlosti mačkání o přetažení světelného bodu na svou stranu.

---

## ⚙️ Power Management & Bezpečnost

Adresovatelné LED pásky WS2812B mohou při plném jasu bílé barvy (RGB) odebírat až $60\,\text{mA}$ na jednu diodu. Při 54 LED diodách by teoretický maximální odběr dosáhl až $3{,}24\,\text{A}$.

V tomto projektu je napájení bezpečně dimenzováno pro standardní USB-C zdroje ($5\,\text{V} / 0{,}5\,\text{A}$) pomocí dvou mechanismů:
* **Globální limit jasu:** `FastLED.setBrightness(64);` (omezení jasu na ~25 %).
* **Dynamický proudový limiter:** Funkce `FastLED.setMaxPowerInVoltsAndMilliamps(5, 500);` průběžně přepočítává a limituje odběr proudové špičky na maximálně $500\,\text{mA}$.

---

## 📜 Licence

Tento projekt je poskytován pod licencí [MIT License](LICENSE).