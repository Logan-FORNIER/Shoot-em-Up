# Shoot'em Up 2D - C++ & SDL3

Jeu **Shoot'em Up 2D** à défilement horizontal développé en **C++20** avec **SDL3** (`SDL3`, `SDL3_ttf` — chargement PNG natif via `SDL_LoadPNG`), sans moteur de jeu.  
Projet réalisé en binôme par **Logan Fornier** et **Edouard Raphaël Laffont**.

---

## Sommaire

1. [Fonctionnalités](#fonctionnalités)
2. [Contrôles](#contrôles)
3. [Architecture du projet](#architecture-du-projet)
4. [Hiérarchie des classes](#hiérarchie-des-classes)
5. [Système data-driven (Niveaux & Configuration)](#système-data-driven-niveaux--configuration)
6. [Compilation et exécution](#compilation-et-exécution)
7. [Améliorations possibles / Ce que l'on aurait pu ajouter](#améliorations-possibles--ce-que-lon-aurait-pu-ajouter)
8. [Crédits & Ressources](#crédits--ressources)
9. [Licence](#licence)

---

## Fonctionnalités

- **Boucle de jeu complète** avec machine à états (`Menu`, `Playing`, `GameOver`, `Victory`, `Credit`) et possibilité de relancer une partie (`R`) après les crédits.
- **Vaisseau joueur** :
  - Déplacement fluide sur 8 directions (vecteur normalisé) borné à la fenêtre.
  - **Tir classique** (clic gauche) et **missiles à tête chercheuse** (clic droit, avec cooldown dédié).
  - **Frames d'invincibilité** temporaires après avoir subi un dégât.
- **Bestiaire & Obstacles** :
  - `HoverEnemy` : ennemi stationnaire qui s'arrête sur la droite et tire régulièrement.
  - `KamikazeEnemy` : fonce directement vers la position du joueur.
  - `SawEnemy` : drone de soutien invoqué par le Boss qui vise la position du joueur.
  - `Obstacle` : astéroïdes destructibles en rotation continue.
- **Boss en 2 phases (`Leviathan`)** :
  - **Phase 1** : charge son arme principale puis libère une grosse boule d'énergie accompagnée d'une salve de 8 scies en éventail (`TryShoot` + `TryShootArc`).
  - **Phase 2** (à ≤ 50 % PV) : déplacement vertical de haut en bas, rafales de 5 tirs ciblés sur le joueur (`TryShootPhase2`) et invocation de renforts (`2 KamikazeEnemy` + `2 SawEnemy`).
- **Rendu & Interface** :
  - Fond spatial en **parallaxe multicouche** (4 plans à vitesses différentes) et rendu pixel-art net (`SDL_SCALEMODE_NEAREST`).
  - Animations par **spritesheets** (`idle`, `move`, `damaged`, `death`, `spawn`, `charge`).
  - Détection de collisions **AABB** (*Axis-Aligned Bounding Box*) avec hitboxes ajustables par ratio.
  - **HUD adaptatif** à la résolution de l'écran (points de vie, score, textes centrés et crédits défilants).
- **Conception data-driven** : niveaux (`config/level.txt`) et équilibrage (`config/config.txt`) modifiables sans recompiler le C++.

---

## Contrôles

> Les déplacements utilisent les scancodes SDL (`W/A/S/D`), ce qui correspond automatiquement à **Z/Q/S/D** sur un clavier **AZERTY** et **W/A/S/D** sur un clavier **QWERTY**.

| Touche / Bouton | Action | Contexte |
| --- | --- | --- |
| `Z` / `W` | Déplacer le vaisseau vers le haut | En jeu |
| `S` | Déplacer le vaisseau vers le bas | En jeu |
| `Q` / `A` | Déplacer le vaisseau vers la gauche | En jeu |
| `D` | Déplacer le vaisseau vers la droite | En jeu |
| **Clic gauche** | Tir principal | En jeu |
| **Clic droit** | Tir de missile à tête chercheuse | En jeu |
| `Espace` ou `Entrée` | Lancer la partie | Menu principal |
| `R` | Recommencer une partie | Écran des crédits |
| `Échap` | Quitter le jeu | À tout moment |

---

## Architecture du projet

### Arborescence des dossiers

```text
.
├── bin/                        # Outils et scripts de génération de solution (SolutionGenerator.exe, make.bat...)
├── config/
│   ├── config.txt              # Paramètres de gameplay, chemins des sprites, hitboxes, ratios
│   ├── level.txt               # Grille texte décrivant les vagues du niveau
│   └── settings.json           # Paramètres du générateur de solution
├── ide/
│   ├── Shootem_Up.sln          # Solution Visual Studio (x64)
│   └── Shootem_Up/             # Projet .vcxproj, filtres et binaires compilés (x64/Debug ou Release)
├── lib/                        # Headers et bibliothèques SDL3 et SDL3_ttf
├── res/
│   └── Shootem_Up/             # Spritesheets, parallaxe, polices TTF, HUD
├── src/
│   └── Shootem_Up/             # Code source C++ (.h / .cpp)
├── LICENSE                     # Licence Apache 2.0
└── README.md
```

### Découpage des modules (`src/Shootem_Up/`)

| Module | Fichiers | Rôle |
| --- | --- | --- |
| **Point d'entrée** | `main.cpp` | Charge `Config`, initialise `RenderingManager` et `GameManager`, lance la boucle principale puis libère proprement SDL. |
| **Orchestration** | `GameManager.h/.cpp` | Gère la machine à états (`Menu`, `Playing`, `GameOver`, `Victory`, `Credit`), le cycle de vie des entités, le spawn progressif du niveau et les collisions. |
| **Rendu & HUD** | `RenderingManager.h/.cpp` | Crée la fenêtre/renderer SDL3 en plein format bureau, dessine le parallaxe, les écrans (menu, victoire, game over, crédits) et le HUD (vie, score). |
| **Entrées** | `InputManager.h/.cpp` | Singleton qui centralise les événements SDL3 (clavier, souris, fermeture de fenêtre). |
| **Niveau & Config** | `Level.h/.cpp`, `Config.h/.cpp` | Parse `level.txt` en grille de `Tile` par colonnes et charge les paires clé/valeur de `config.txt`. |
| **Graphisme & Maths** | `Sprite.h/.cpp`, `Animation.h/.cpp`, `Parallax.h/.cpp`, `Vector2.h/.cpp` | Gestion des textures SDL3, découpage animé de spritesheets, défilement parallaxe et opérations vectorielles 2D. |
| **Entités de jeu** | `Entity`, `player`, `Enemy`, `HoverEnemy`, `KamikazeEnemy`, `SawEnemy`, `Boss`, `Obstacle`, `Projectile`, `HomingProjectile` | Logique de déplacement, tirs, animations, points de vie et hitboxes AABB de chaque objet du jeu. |

---

## Hiérarchie des classes

```text
Entity
├── Player
├── Obstacle
├── Projectile
│   └── HomingProjectile
└── Enemy (abstraite)
    ├── HoverEnemy
    ├── KamikazeEnemy
    ├── SawEnemy
    └── Boss
```

### Flux d'une frame en jeu (`GameState::Playing`)

```text
InputManager::Update()
   │
   ├──► Progression du niveau (spawn d'une colonne de Level toutes les 1s, attente avant le Boss)
   ├──► Player::Input() + TryShoot() / TryShootHoming()
   ├──► Player::Update()
   ├──► GameManager::UpdateEnemies()      (Update + TryShoot / TryShootArc / TryShootPhase2 + contact)
   ├──► GameManager::UpdateObstacles()    (Update + contact + sortie d'écran)
   ├──► GameManager::UpdateProjectiles()  (Update + findTarget + CheckProjectileHit + sortie d'écran)
   └──► GameManager::Render()             (Parallax → Obstacles → Enemies → Projectiles → Player → HUD)
```

---

## Système data-driven (Niveaux & Configuration)

### Format du fichier de niveau (`config/level.txt`)

Le niveau est décrit sous forme d'une grille ASCII où **chaque colonne correspond à une vague** qui apparaît progressivement au fil du temps, et **chaque ligne correspond à une hauteur d'apparition** répartie sur l'écran :

| Caractère | Élément |
| --- | --- |
| `-` | Case vide |
| `#` | Obstacle destructible (`Obstacle`) |
| `H` | Ennemi tireur stationnaire (`HoverEnemy`) |
| `K` | Ennemi kamikaze (`KamikazeEnemy`) |
| `B` | Boss final (`Boss`) — attend que les ennemis précédents soient éliminés avant d'apparaître |

### Fichier de configuration (`config/config.txt`)

Permet d'ajuster sans recompiler :
- Les chemins des sprites, du fond parallaxe et du fichier de niveau (`LEVEL_PATH`).
- Les vitesses, points de vie, dégâts, cooldowns de tir et ratios de taille par rapport à la hauteur d'écran (`*_HEIGHT_RATIO`).
- Les marges de hitboxes (`*_HITBOX_LEFT`, `RIGHT`, `TOP`, `BOTTOM`) exprimées en pourcentage de la taille affichée (`0.0f` à `0.5f`).

---

## Compilation et exécution

### Prérequis
- **Windows** (x64)
- **Visual Studio** avec la charge de travail *Développement Desktop en C++* (standard **C++20**, toolset `v145`, solution régénérable via `bin/make.bat`)
- Les bibliothèques **SDL3** et **SDL3_ttf** sont déjà incluses dans le dépôt (`lib/`).

### Lancer le projet
1. Cloner le dépôt :
   ```bash
   git clone https://github.com/Logan-FORNIER/Shoot-em-Up.git
   ```
2. Ouvrir `ide/Shootem_Up.sln` dans Visual Studio.
3. Sélectionner la configuration **Debug** ou **Release** en **x64**.
4. Compiler et lancer (`F5` ou `Ctrl + F5`).

---

## Améliorations possibles / Ce que l'on aurait pu ajouter

Avec plus de temps de développement, voici les évolutions que nous aurions aimé intégrer :

- **Audio (musique & effets sonores)** : intégration de `SDL3_mixer` (ou `SDL_AudioStream`) pour la musique de fond, les bruits de tirs, d'impacts, d'explosions et de changement de phase du Boss.
- **Barre de vie du Boss à l'écran** : finaliser l'affichage HUD de la barre de vie du Boss (les sprites `bar_boss.png` et `fill_red.png` sont déjà prêts dans `res/`).
- **Validation stricte des fichiers de niveau** : vérification complète dans `Level` (fichier absent, fichier vide, lignes de longueurs inégales, caractères inconnus) avec affichage d'un message d'erreur explicite et arrêt propre.
- **Menu Pause & Options** : touche `P` pour mettre la partie en pause, réglage du volume et choix de difficulté.
- **Rotation visuelle des projectiles** : étendre la rotation à `Sprite::Draw` (déjà utilisée dans `Obstacle::Draw` via `SDL_RenderTextureRotated`) pour orienter les missiles à tête chercheuse et les tirs diagonaux selon leur vecteur direction.
- **Power-ups & système de combo** : bonus lâchés par les ennemis (soin, bouclier temporaire, cadence de tir augmentée, tir multiple) et multiplicateur de score + sauvegarde du meilleur score (*High Score*).
- **Plusieurs niveaux & ennemis variés** : enchaînement de plusieurs fichiers `level_1.txt`, `level_2.txt`, etc., avec des thèmes visuels et des patterns d'ennemis différents.
- **Nettoyage des ressources & gestion mémoire moderne** : remplacement progressif des pointeurs nus (`new`/`delete`) par des pointeurs intelligents (`std::unique_ptr`), un destructeur propre pour libérer `Boss::m_chargeSprite`, et un mode debug activable par touche pour visualiser les hitboxes AABB.
- **Portabilité & build multiplateforme** : ajout d'un `CMakeLists.txt` pour compiler facilement sous Linux et macOS en plus de Visual Studio.

---

## Crédits & Ressources

- **Développement** : Edouard Raphaël Laffont & Logan Fornier
- **Sprites & HUD** : *Sci-Fi Starships* par **MEKAI GAMES**
- **Décors parallaxe** : *2D Space Parallax Backgrounds* par **Groggy Goblin Games**
- **Polices** : *Bruno Ace SC* (Astigmatic, Google Fonts) & *Press Start 2P* (CodeMan38, Google Fonts)
- **Bibliothèques** : SDL3, SDL3_ttf

---

## Licence

Ce projet est distribué sous licence **Apache 2.0** — voir le fichier [LICENSE](LICENSE) pour plus de détails.
