- [9b] 3D objekty
	- (2b) Objekty ako unikátne 3D polygonálne modely {just some 3d object} [!Done]
	- (2b) Unikátne mapovanie textúr pomocou UV koordinátov na 3D objekt [!Done]
	- (2b) Efektívne inštancovanie 3D objektu: zobrazenie aspoň 5000 inštancií za použitia OpenGL inštancovania [!Done](needs testing on smaller objects)
	- (2b) Priesvitné objekty {transparent objects} [Almost Done]
		- Správne vykreslenie priesvitných a nepriesvitných objektov v jednej
			scéne - napr. usporiadať priesvitné objekty a vykreslovať ich od
			najvzdialenejších po najbližšie ku kamere
	- (1b) Objekt s využitím hrbolatej textúry (normal mapping) {something with outcoming things in a texture} [!Done]
- [8b] Scéna
	- (2b) Procedurálne generovaná scéna [!Done]
		- Obmedzenia a lokácia objektov definovaná (ne-)deterministickým algoritmom a/alebo na základe dátovej štruktúry
	- (4b) Hierarchická reprezentácia scény
		- Každá scéna bude mať logické priestorové usporiadanie (napr. podlaha, pozadie, obloha, strop, steny...) implementované pomocou grafu scény, ktorý bude implementovaný min. ako stromová dátová štruktúra
		- Využitie hierarchickej transformácie v scéne
			- Aspoň 2 levely hierarchie medzi 3-mi objektmi
			- Použitie kompozície maticových transformácii
	- (2b) Využitie techniky mapovania na kocku (cube mapping) [!Done]
		- na vytvorenie tzv. Sky-box-u, alebo
		- na mapovanie okolitého prostredia na povrch objektu (tzv. Environment Mapping)
			{could be used for water reflection or distant objects on the horizon}
- [6b] Animované objekty
	- (2b) Procedurálna animácia
		- Simulácia komplexného správania/rozhodovania sa objektu (logické vetvenie, cyklus, uzavretá metóda s parametrami) {any physical movement of objects, or random movement}
	- (3b) Animácia na základe dát uložených v kľúčových snímkoch a interpolácie
		- Kľúčový snímok je reprezentovaný samostatnou dátovou štruktúrou, ktorá uchováva transformácie objektu (min. pozícia a natočenie) v čase
	-  (1b) Animácia riadená komplexnými animačnými krivkami pre plynulý pohyb (lineárna interpolácia a smoothstep funkcia nestačí) {it is extension of 2. animation}
- [7b] Simulácia, časticový systém {physics}
	- (3b) Efektívna kolízia medzi objektami
		- Implementovaná pomocou testov s tzv. ohraničujúcimi telesami
		- Dynamická odozva na kolíziu, t.j. správny odraz od nakloneného/šikmého povrchu podľa normály povrchu v mieste kolízie
	- (2b) Simulácia aspoň s dvoma silami s použitím vektorovej algebry
		- Musí sa počítať okrem rýchlosti aj zrýchlenie, napr. gravitácia + vietor, a musí podporovať hmotnosť telies
		- Správna implementácia numerickej integrácie, napr. semi-implicitná Eulerova integrácia, alebo RK4
	- (2b) Simulácia pevných telies (rigid bodies) so správný výpočtom síl, kombinácie lineárneho a uhlového pohybu, a aplikácie krútiaceho momentu
- [3b] Práca s kamerou [!Done]
	- (1b) Kamera s perspektívnou projekciou, správna zmena veľkosti okna a zobrazovacieho priestoru
	- (2b) Animovaná kamera pomocou kľúčových snímkov, ktoré obsahujú informáciu v danom čase kde sa kamera nachádza a kam sa pozerá, použitie inej ako lineárnej interpolácie
- [13b] Osvetlenie za pomoci viacerých svetelných zdrojov
	- (3b) Použitie všetkých typov zdrojov svetla s príslušnými parametrami:
	smerové {sunlight}, bodové {lamp}, reflektor {flashlight}
	- (1b) Zmena pozície a orientácie zdrojov svetla a odtieňov farby osvetlenia
	- (1b) Správne kombinovať difúzne svetlo z 2 zdrojov svetla s difúznymi
	materiálmi
	- (2b) Správny Phongov osvetlovací model s viacerými (aspoň 3) zdrojmi
	svetla, pričom musí byť splnené:
		- Správne tlmenie svetla na základe hĺbky
		- Použité aspoň tri zložky farby materiálu a tri zložky farby svetla
		- Správne kombinovať zložky farby materialu a zložky farby svetla
	- (1b) Implementácia Blinn-Phongovho modifikovaného osvetľovacieho
	modelu
	- (1b) HDR zobrazenie s použitím mapovania tónov (tone mapping) a gama
	korekcie
	- Tiene implementované:
		- (1b) jednoduchým spôsobom, pričom tien sa musí prepočítavať
		vzhľadom na vzájomnú pozíciu a vzdialenosť objektu a zdroja
		svetla - tieň nesmie byt "staticky" prilepeny k objektu
		- (4b) pomocou shadow-maps
- [4b] Post-processing
	- Zobrazenie scény s aplikovaným post-processing filtrom
		- (1b) základný per-pixel filter napr. grayscale
		- cez framebuffer
			- (2b) konvolučný filter
			- (4b) pokročilý filter, napr. bloom