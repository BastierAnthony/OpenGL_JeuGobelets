# Jeu de Bonneteau 

## Auteur

Anthony Bastier, TSI25

## Description

Le jeu des gobelets, aussi appelé bonneteau, est un jeu où une bille est placée dans un gobelet au hasard parmi trois. Les gobelets sont ensuite mélangés rapidement pour perdre le joueur. Ce dernier doit ensuite deviner dans quel gobelet se trouve la bille. Le rendu est un jeu interactif où l'on peut modifier les trajectoires pour les rendre chaotiques !

### Fonctionnalités graphiques
- Rendu 3D avec shaders personnalisés
- Système d'éclairage ambient & ponctuel 
- Textures et UV mapping
- Déplacement fluide des objets
- Interface utilisateur en temps réel

## Prérequis

### Système d'exploitation

-   Linux / Windows / macOS

### Outils de compilation

-   CMake (version 3.5 ou supérieure)
-   Compilateur C++ compatible C++11

## Bibliothèques utilisées

### Bibliothèques graphiques principales

-   OpenGL
-   GLFW
-   GLEW
-   GLU

### Interface utilisateur

-   **ImGui**  :
    -   Backends : GLFW et OpenGL3
    -   Localisation :  `external/imgui/`

## Installation

### 1. Cloner le projet

bash

```bash
git clone https://github.com/BastierAnthony/OpenGL_JeuGobelets
cd OpenGL_JeuGobelets
```

### 2. Installer ImGui

bash

```bash
mkdir -p external
cd external
git clone https://github.com/ocornut/imgui.git
cd ..
```

### 3. Compiler le projet

bash

```bash
mkdir -p build/release/
cd build/release
cmake ../..
make
```

## Lancement du jeu

### Sous Linux/macOS

bash

```bash
./OpenGL
```

### Sous Windows

bash

```bash
OpenGL.exe
```

## Structure du projet

```
opengl_evaluation/
├── CMakeLists.txt
├── README.md
├── main.cpp              # Point d'entrée principal
├── *.cpp                 # Fichiers sources
├── *.h                   # Fichiers d'en-tête
│   ├── camera.h          # Gestion de la caméra 3D
│   ├── controls.h        # Contrôles utilisateur
│   ├── navigationcontrols.h	
│   ├── renderer.h        # Moteur de rendu
│   ├── shader.h          # Gestion des shaders
│   ├── mesh.h            # Structure de maillage 3D
│   ├── object.h          # Objets 3D
│   ├── texture.h         # Gestion des textures
│   ├── vertexarray.h     # Vertex Array Objects
│   ├── vertexbuffer.h    # Vertex Buffer Objects
│   ├── uvbuffer.h        # Coordonnées de texture
│   ├── pointlight.h      # Éclairage ponctuel
│   ├── loadobj.h         # Chargement de modèles .obj
│   └── userinterface.h   # Interface ImGui
└── external/
    └── imgui/            # Bibliothèque ImGui
```
