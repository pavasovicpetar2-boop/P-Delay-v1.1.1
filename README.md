# P-Delay 1.1.0

Stereo VST3 delay za macOS. Sadrži glazbeno i vremensko trajanje, Feedback, Width, Mix, Color (LoFi, Saturation, Chorus, Flanger) i 24 dB/oct EQ.

## Nadogradnja postojećih projekata

Verzija 1.1.0 zadržava naziv P-Delay, VST3 kodove proizvođača i plugina te ID-eve i redoslijed postojećih parametara. Novi parametri dodani su na kraj. Stari spremljeni projekti trebali bi se otvoriti s postavkama prethodnog plugina ako je prethodni plugin izgrađen iz ovog izvornog koda. Novi parametri koji nedostaju u starom projektu učitavaju se na 0%.

Chorus zadržava ID prethodne kontrole Modulation. Ako si koristio raniju razvojnu verziju s LoFi bit-depth redukcijom, ista vrijednost u 1.1.0 sada smanjuje sample rate i zvučat će drukčije. Prvo provjeri kopiju projekta. Za potpuno stari zvuk sačuvaj originalni VST3.

## GitHub build

1. Raspakiraj izvorni ZIP. U korijenu repozitorija trebaju biti `CMakeLists.txt`, `Source`, `tests` i `.github/workflows/build.yml`.
2. U postojećem GitHub repozitoriju zamijeni te datoteke. Provjeri da je ažuriran i skriveni `.github/workflows/build.yml`. Ako ga preglednik ne prenese, napravi ili uredi datoteku na toj putanji u GitHubu.
3. Potvrdi promjene s Commit changes. U kartici Actions otvori novi Build VST3 (macOS).
4. Nakon zelenog uspješnog builda preuzmi artefakt `P-Delay-1.1.0-mac`. Raspakiraj preuzeti ZIP, zatim `P-Delay-1.1.0-mac.zip`. Dobit ćeš `P-Delay.vst3`.

Workflow provjerava identitet i ID-eve parametara, verziju te arm64 i x86_64 arhitekture. To je provjera izvornog koda i izgrađene datoteke, bez testa učitavanja stvarnog REAPER projekta.

## Zamjena na Macu

1. Spremi projekt i napravi sigurnosnu kopiju `.rpp` datoteke. Zatvori REAPER.
2. U Finderu otvori `~/Library/Audio/Plug-Ins/VST3/`. Premjesti stari `P-Delay.vst3` u zasebnu mapu izvan VST3 mapa, primjerice Documents/P-Delay-backup. Sačuvaj ga.
3. Kopiraj novi `P-Delay.vst3` u `~/Library/Audio/Plug-Ins/VST3/`. U VST3 mapama ostavi samo jednu verziju.
4. Build nema Apple Developer ID potpis ni notarizaciju. Ako macOS blokira baš ovaj vlastiti build, nakon provjere izvora možeš u Terminalu ukloniti oznaku karantene ovom naredbom:
   `xattr -dr com.apple.quarantine "$HOME/Library/Audio/Plug-Ins/VST3/P-Delay.vst3"`
5. Pokreni REAPER. Ako treba, u Preferences > Plug-ins > VST pokreni rescan. Otvori kopiju starog projekta i provjeri postavke, automatizaciju i zvuk prije spremanja.
6. Ako treba vratiti staru verziju, zatvori REAPER, ukloni novu iz VST3 mape i vrati sigurnosnu kopiju starog plugina.

## Color

LoFi koristi niskopropusni filtar i sample-and-hold na odgođenom signalu. Raspon 0–100% ide od bypassa do 1/16 host sample ratea. Waves H-Delay ima LoFi prekidač i ne navodi internu stopu u [priručniku](https://assets.wavescdn.com/pdf/plugins/h-delay-hybrid-delay.pdf#page=4). Ovdje je kontinuirana kontrola vlastiti odabir.

Chorus mijenja vrijeme delaya trokutastim LFO-om od 0,6 Hz, do 5 ms. Flanger dodaje kratki modulirani delay na wet signal, uz sweep od 0,25 Hz. Stereo kanali imaju pomak faze. Oba parametra imaju raspon 0–100%.

Build traži univerzalni arm64/x86_64 VST3 za macOS 11 ili noviji. JUCE 8.0.4 preuzima se tijekom builda. Izvorni kod nije lokalno kompajliran ni poslušan u REAPER-u.
