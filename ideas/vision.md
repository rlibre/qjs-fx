# qjs-fx — Architecture de plugins natifs, caméra et OpenCV

## Objectif

Faire évoluer qjs-fx pour permettre l'intégration de bibliothèques natives externes sous forme de plugins optionnels.

Les deux premiers plugins seront :

- `plugin/camera` : acquisition vidéo en temps réel.
- `plugin/opencv` : traitement d'images et vision par ordinateur.

Cette évolution doit permettre à qjs-fx de devenir également une plateforme de développement d'applications de vision industrielle, de robotique, de métrologie, de traitement vidéo et de réalité augmentée.

L'architecture de plugins doit être générique et réutilisable pour intégrer ultérieurement d'autres bibliothèques natives.

## 1. Principes fondamentaux

- Ne pas alourdir le moteur principal.
- Ne pas rendre OpenCV obligatoire.
- Préserver la simplicité de qjs-fx.
- Préserver la compatibilité avec les applications existantes.
- Réutiliser au maximum les mécanismes existants de binding C++/JavaScript.
- Éviter les copies mémoire inutiles.
- Préserver la fluidité du rendu graphique.
- Garantir une gestion rigoureuse des ressources natives.
- Préserver la possibilité de produire un exécutable autonome.
- Conserver une architecture portable, même si Windows et MinGW constituent la première plateforme cible.

Avant toute modification, analyser précisément l'architecture actuelle de qjs-fx, son système de compilation, son runtime QuickJS, son système de modules, ses bindings natifs et son renderer WebGPU.

Ne pas réimplémenter des mécanismes déjà présents.

## 2. Infrastructure générique de plugins natifs

Mettre en place un système de plugins natifs permettant d'ajouter de nouveaux modules JavaScript sans modifier directement le cœur du moteur.

Exemple d'utilisation :

```js
import { Camera } from "plugin/camera";
import * as cv from "plugin/opencv";
```

### Chargement dynamique

Permettre le chargement de bibliothèques dynamiques :

- `.dll` sous Windows.
- `.so` sous Linux.
- `.dylib` sous macOS, lorsque cette plateforme sera supportée.

Chaque plugin doit pouvoir déclarer :

- Son identifiant.
- Son nom.
- Sa version.
- Sa version d'ABI.
- Les versions compatibles de qjs-fx.
- Ses modules JavaScript.
- Ses dépendances.
- Ses permissions.
- Ses déclarations TypeScript.
- Ses fonctions d'initialisation et de nettoyage.

Définir une interface C versionnée entre le moteur et les plugins.

Éviter d'exposer directement des objets C++ complexes à travers les frontières des bibliothèques dynamiques.

Étudier particulièrement les contraintes d'ABI de QuickJS, les allocateurs, les conventions d'appel et les incompatibilités potentielles entre compilateurs.

Ne jamais créer une seconde instance indépendante du moteur QuickJS dans un plugin.

### Liaison statique

Prévoir également la possibilité de compiler statiquement certains plugins dans un exécutable autonome.

Le système d'enregistrement des modules doit être commun aux deux modes.

Un programme JavaScript ne doit pas nécessiter de modification selon que ses plugins sont chargés dynamiquement ou liés statiquement.

### Intégration avec l'outillage

Intégrer les plugins au fonctionnement normal de qjs-fx :

- Résolution des imports.
- Compilation des packages.
- Validation des dépendances.
- Génération des déclarations TypeScript.
- Débogage.
- Rechargement des programmes.
- Construction des exécutables autonomes.

Proposer une déclaration explicite des plugins dans `qjsfx.json`, par exemple :

```json
{
    "plugins": {
        "camera": "1.0",
        "opencv": "1.0"
    }
}
```

Adapter cette syntaxe aux conventions réelles de qjs-fx.

Produire des messages d'erreur explicites lorsqu'un plugin est absent, incompatible ou impossible à charger.

### Sécurité et cycle de vie

- Charger uniquement les plugins explicitement autorisés.
- Éviter les recherches de DLL dans des répertoires non maîtrisés.
- Détecter les doublons et les incompatibilités d'ABI.
- Gérer correctement les ressources lors du rechargement d'un programme.
- Arrêter les threads natifs avant destruction du contexte JavaScript.
- Ne jamais décharger une bibliothèque tant que des objets, callbacks ou finalizers peuvent référencer son code.
- Documenter le fait qu'un plugin natif est du code de confiance et n'est pas isolé par le sandbox JavaScript.

## 3. Abstraction commune des images : ImageBuffer

Créer une abstraction native commune permettant d'échanger efficacement des images entre :

- Les caméras.
- OpenCV.
- QuickJS.
- Le renderer WebGPU.
- Les futurs plugins.

Exemple d'interface JavaScript :

```typescript
interface ImageBuffer {
    readonly width: number;
    readonly height: number;
    readonly stride: number;
    readonly format: PixelFormat;
    readonly timestamp: number;
    readonly byteLength: number;

    readonly pixels: Uint8Array;

    clone(): ImageBuffer;
    dispose(): void;
}
```

Prévoir progressivement les formats suivants :

```text
GRAY8
GRAY16
RGB8
BGR8
RGBA8
BGRA8
FLOAT32
YUY2
NV12
```

Pour les formats multiplanaires comme NV12, définir une représentation adaptée avec un stride et un offset par plan.

### Gestion mémoire

L'objectif principal est de réduire les copies mémoire.

- Utiliser des buffers natifs avec comptage de références.
- Permettre l'accès aux pixels depuis JavaScript via des TypedArray lorsque cela est possible.
- Permettre à OpenCV de référencer directement les buffers compatibles.
- Gérer correctement les strides, les régions d'intérêt et les formats non contigus.
- Définir précisément la propriété et la durée de vie de chaque buffer.
- Garantir qu'un buffer ne sera pas libéré ou réutilisé tant qu'une vue JavaScript ou OpenCV le référence.
- Prévoir un mécanisme de réutilisation des buffers.
- Éviter les allocations systématiques à chaque image.
- Rendre les opérations de libération explicites et sûres.

Ne pas promettre un zero-copy intégral lorsque des conversions de format ou des transferts CPU/GPU sont nécessaires.

## 4. Plugin Camera

Créer un plugin natif `plugin/camera` permettant l'acquisition vidéo en temps réel.

### Backend

Privilégier l'API caméra de SDL3 si elle répond aux besoins.

Étudier notamment :

- SDL_GetCameras.
- SDL_GetCameraSupportedFormats.
- SDL_OpenCamera.
- SDL_AcquireCameraFrame.
- SDL_ReleaseCameraFrame.
- SDL_CloseCamera.

Tenir compte des options de compilation actuelles de SDL3 et de l'éventuelle désactivation du sous-système caméra.

Si nécessaire, prévoir une abstraction interne permettant d'ajouter ultérieurement d'autres backends :

- Media Foundation.
- V4L2.
- DirectShow.
- GStreamer.
- GenICam.
- GigE Vision.
- USB3 Vision.

Ne pas rendre ces backends supplémentaires obligatoires.

### Fonctionnalités

- Énumération des caméras.
- Identification des périphériques.
- Sélection d'une caméra.
- Énumération des résolutions disponibles.
- Énumération des fréquences d'acquisition.
- Sélection du format de pixels.
- Acquisition non bloquante.
- Horodatage des images.
- Gestion de plusieurs caméras simultanément.
- Détection des déconnexions.
- Fermeture et libération des ressources.
- Statistiques d'acquisition.
- Comptage des images perdues.
- Gestion des permissions.

Lorsque le backend le permet, exposer également :

- Exposition.
- Gain.
- Luminosité.
- Contraste.
- Balance des blancs.
- Focus.
- Exposition automatique.
- Déclenchement manuel.

Exposer les capacités réellement disponibles pour chaque périphérique, sans inventer des propriétés non supportées.

### API JavaScript proposée

```js
import {
    Camera,
    listCameras
} from "plugin/camera";

const devices = listCameras();

const camera = new Camera({
    device: devices[0].id,
    width: 1280,
    height: 720,
    fps: 30,
    format: "RGBA8"
});

camera.start();

const frame = camera.read();

if (frame) {
    console.log(frame.width);
    console.log(frame.height);
    console.log(frame.timestamp);
}

camera.stop();
camera.close();
```

`camera.read()` doit être non bloquant et retourner une nouvelle image disponible ou `null`.

Utiliser une stratégie privilégiant l'image la plus récente pour éviter l'accumulation de latence.

Prévoir des buffers multiples si nécessaire.

Ne jamais appeler directement le contexte QuickJS depuis un thread d'acquisition externe.

## 5. Intégration avec le renderer WebGPU

Permettre l'affichage direct des images provenant des plugins.

Exemple d'utilisation :

```js
import { Camera } from "plugin/camera";
import { newImage } from "qjsfx/graphics";

let camera;
let image;

export function load() {
    camera = new Camera({
        width: 1280,
        height: 720,
        fps: 30,
        format: "RGBA8"
    });

    camera.start();

    image = newImage(camera.width, camera.height);
}

export function update(dt) {
    const frame = camera.read();

    if (frame) {
        image.replacePixels(frame);
    }
}

export function draw(g) {
    g.clear(0.05, 0.06, 0.08);
    g.draw(image, 0, 0);
}
```

Cette API représente une cible à implémenter, en conservant la compatibilité avec les signatures existantes.

Permettre progressivement :

- Le transfert d'un ImageBuffer vers une texture GPU.
- La mise à jour partielle d'une texture.
- L'affichage d'images monochromes.
- La conversion GPU de certains formats vidéo via WGSL, lorsque l'architecture le permet.
- Le redimensionnement à l'affichage.
- L'application de shaders aux flux vidéo.
- La superposition de graphiques 2D et de données d'analyse.
- L'utilisation d'une image vidéo dans une scène 3D lorsque les capacités du renderer le permettent.

Éviter les conversions RGBA systématiques lorsque des formats plus efficaces peuvent être utilisés directement.

## 6. Plugin OpenCV

Créer un plugin natif `plugin/opencv` fournissant une interface JavaScript moderne vers OpenCV.

Utiliser directement la bibliothèque C++ native.

Ne pas utiliser OpenCV.js, WebAssembly ou une implémentation JavaScript d'OpenCV.

### Compilation modulaire

Commencer avec :

```text
opencv_core
opencv_imgproc
```

Ajouter progressivement :

```text
opencv_imgcodecs
opencv_calib3d
opencv_features2d
opencv_video
opencv_videoio
opencv_objdetect
opencv_dnn
```

Vérifier la disponibilité des fonctionnalités ArUco selon la version d'OpenCV utilisée.

Éviter `opencv_highgui`, puisque qjs-fx dispose de son propre système graphique et événementiel.

Permettre une compilation minimale afin de réduire la taille des plugins et de leurs dépendances.

### Classe Mat

Exposer une représentation JavaScript de `cv::Mat`.

Elle doit supporter :

- Les dimensions.
- Le type des éléments.
- Le nombre de canaux.
- Le stride.
- L'accès aux données.
- La création d'images.
- Les régions d'intérêt.
- La copie explicite.
- La conversion de type.
- La libération des ressources.
- L'interopérabilité avec ImageBuffer.

Éviter de recopier systématiquement les données lors des conversions entre Mat et ImageBuffer.

### API de traitement d'images

Implémenter progressivement les fonctions suivantes.

**Conversions et transformations :**

- cvtColor.
- resize.
- rotate.
- flip.
- crop.
- warpAffine.
- warpPerspective.
- remap.

**Filtres :**

- GaussianBlur.
- medianBlur.
- bilateralFilter.
- boxFilter.
- filter2D.
- Sobel.
- Laplacian.

**Segmentation :**

- threshold.
- adaptiveThreshold.
- inRange.
- connectedComponents.

**Morphologie :**

- erode.
- dilate.
- morphologyEx.
- getStructuringElement.

**Détection et géométrie :**

- Canny.
- findContours.
- contourArea.
- arcLength.
- boundingRect.
- minAreaRect.
- minEnclosingCircle.
- approxPolyDP.
- convexHull.
- moments.
- HoughLines.
- HoughCircles.

**Analyse et statistiques :**

- histogrammes.
- mean.
- meanStdDev.
- minMaxLoc.
- normalize.
- matchTemplate.

**Calibration et robotique :**

- calibrateCamera.
- undistort.
- solvePnP.
- projectPoints.
- Détection ArUco.
- Estimation de pose.
- Optical flow.

**Intelligence artificielle, dans une phase ultérieure :**

- Chargement de modèles ONNX compatibles.
- Inférence via OpenCV DNN.
- Détection d'objets.
- Classification.
- Segmentation.

### API JavaScript

Conserver une API proche des conventions OpenCV, tout en restant naturelle en JavaScript.

Exemple :

```js
import * as cv from "plugin/opencv";

const gray = cv.cvtColor(
    frame,
    cv.COLOR_RGBA2GRAY
);

const blurred = cv.gaussianBlur(
    gray,
    { width: 5, height: 5 },
    1.5
);

const edges = cv.canny(
    blurred,
    50,
    150
);

const contours = cv.findContours(edges);

for (const contour of contours) {
    const area = cv.contourArea(contour);
    const rect = cv.boundingRect(contour);
}
```

Permettre également la réutilisation de matrices de destination afin d'éviter les allocations à chaque frame.

Ne pas chercher à exposer immédiatement l'intégralité des API OpenCV.

Privilégier une API cohérente, correctement documentée, performante et sûre.

Intercepter les exceptions C++ d'OpenCV et les convertir en exceptions JavaScript explicites.

## 7. Traitements asynchrones

Les traitements OpenCV coûteux ne doivent pas bloquer la boucle de rendu.

Étudier une architecture optionnelle de tâches natives exécutées dans un pool de threads.

Exemple d'API cible :

```js
const result = await cv.processAsync(
    frame,
    pipeline
);
```

Contraintes :

- Aucun accès concurrent non autorisé à QuickJS.
- Résolution des Promises sur le thread JavaScript.
- Gestion correcte des buffers partagés.
- Annulation des traitements.
- Limitation de la taille des files d'attente.
- Gestion de la pression lorsque l'acquisition est plus rapide que le traitement.
- Nettoyage complet lors de l'arrêt ou du rechargement du programme.

Commencer par une API synchrone fonctionnelle et mesurable avant d'introduire les traitements asynchrones.

## 8. Démonstration industrielle : Vision Studio

Créer une démonstration `demos/vision`.

Cette application doit constituer une véritable vitrine des capacités de qjs-fx en matière de vision industrielle.

### Direction graphique

Créer une interface professionnelle inspirée des logiciels de vision industrielle, de métrologie et d'inspection automatisée.

Utiliser `stdlib/ui`.

Adopter une esthétique moderne :

- Anthracite.
- Gris acier.
- Bleu technique.
- Vert pour les contrôles conformes.
- Rouge pour les défauts.
- Orange pour les avertissements.

Ne pas créer une interface ressemblant à un jeu vidéo ou à une simple page de démonstration technique.

### Organisation de l'interface

**Barre supérieure :**

- Sélection de la caméra.
- Résolution.
- Fréquence d'acquisition.
- Démarrage.
- Pause.
- Capture.
- Enregistrement.
- Chargement et sauvegarde des configurations.

**Panneau gauche :**

- Sources vidéo.
- Pipeline de traitement.
- Filtres disponibles.
- Outils de mesure.
- Profils d'inspection.

**Zone centrale :**

- Flux vidéo en temps réel.
- Image originale.
- Image traitée.
- Affichage côte à côte.
- Zoom et déplacement.
- Régions d'intérêt.
- Contours détectés.
- Rectangles englobants.
- Repères de mesure.
- Annotations graphiques.

**Panneau droit :**

- Paramètres de traitement.
- Seuils.
- Paramètres des filtres.
- Paramètres de détection.
- Histogrammes.
- Résultats numériques.
- Tolérances dimensionnelles.

**Panneau inférieur :**

- FPS d'acquisition.
- FPS de rendu.
- Temps de traitement OpenCV.
- Latence totale.
- Images perdues.
- Nombre d'objets détectés.
- Journal des événements.

### Modes de démonstration

Implémenter plusieurs modes accessibles par des onglets.

**Live Camera**

Affichage direct d'une ou plusieurs caméras.

**Image Processing**

Visualisation interactive des filtres et transformations OpenCV.

**Object Detection**

Détection des contours, formes, objets et couleurs.

**Industrial Inspection**

Contrôle qualité de pièces avec résultats PASS/FAIL.

**Measurement**

Mesures de distances, diamètres, surfaces et angles.

Les mesures physiques doivent être conditionnées à une calibration correcte. Ne pas présenter des distances en pixels comme des mesures réelles en millimètres.

**Tracking**

Suivi d'objets dans le temps.

**Calibration**

Calibration optique et correction de la distorsion.

**Augmented Reality**

Détection de marqueurs ArUco, estimation de pose et superposition de modèles 3D qjs-fx.

## 9. Éditeur visuel de pipelines

Dans une seconde phase, créer un éditeur nodal inspiré de LabVIEW, Node-RED et des logiciels de vision industrielle.

Chaque nœud représente une opération.

Exemple :

```text
Camera
   │
   ▼
Grayscale
   │
   ▼
Gaussian Blur
   │
   ▼
Threshold
   │
   ▼
Morphology
   │
   ▼
Contours
   │
   ▼
Measurement
   │
   ▼
PASS / FAIL
```

Fonctionnalités :

- Création et suppression de nœuds.
- Déplacement des nœuds.
- Connexions entre entrées et sorties.
- Validation des types de données.
- Paramètres éditables.
- Aperçu des images intermédiaires.
- Activation et désactivation des nœuds.
- Affichage des performances individuelles.
- Sauvegarde JSON des pipelines.
- Chargement de pipelines.
- Détection des cycles invalides.
- Réutilisation des buffers intermédiaires.
- Exécution automatique du graphe.

Permettre éventuellement la génération d'un programme JavaScript équivalent au pipeline visuel.

Cette fonctionnalité doit devenir un composant générique réutilisable dans d'autres applications qjs-fx.

## 10. Réalité augmentée et intégration 3D

Exploiter conjointement OpenCV et le moteur 3D de qjs-fx.

Créer une démonstration capable de :

- Détecter un marqueur ArUco imprimé.
- Calculer sa position et son orientation.
- Construire une projection correspondant aux paramètres intrinsèques de la caméra.
- Superposer des axes XYZ.
- Afficher un véritable modèle GLB au-dessus du marqueur.
- Déplacer le modèle en fonction du mouvement de la caméra.
- Afficher des annotations techniques.

Analyser précisément les différences de conventions matricielles et de repères entre OpenCV et qjs-fx.

Adapter si nécessaire le système de rendu pour permettre la composition correcte du flux vidéo et des objets 3D, notamment l'ordre de rendu du fond vidéo.

Les objets doivent rester correctement alignés avec le marqueur réel.

Cette démonstration doit illustrer le potentiel de qjs-fx pour la maintenance industrielle assistée, la robotique et la réalité augmentée.

## 11. Performances

Fixer les objectifs suivants :

- Acquisition Full HD à 30 FPS.
- Support du 60 FPS lorsque le matériel le permet.
- Rendu graphique à 60 FPS.
- Faible latence.
- Consommation mémoire stable.
- Nombre minimal de copies CPU.
- Réutilisation des ressources GPU.
- Aucun blocage prolongé de la boucle principale.

Ces valeurs sont des objectifs à mesurer sur du matériel réel, pas des performances garanties.

Ajouter des benchmarks permettant de mesurer :

- Acquisition seule.
- Conversion des formats.
- Copies mémoire.
- Transfert CPU/GPU.
- Temps de traitement OpenCV.
- Latence de bout en bout.
- Consommation mémoire.
- Impact des traitements sur le rendu.

Tester plusieurs résolutions, notamment 720p, 1080p et 4K.

## 12. Architecture proposée

```text
plugins/
├── sdk/
│   ├── qjsfx_plugin.h
│   └── README.md
├── camera/
│   ├── camera_module.cpp
│   ├── camera_module.d.ts
│   ├── camera_backend.h
│   ├── camera_sdl.cpp
│   └── premake5.lua
└── opencv/
    ├── opencv_module.cpp
    ├── opencv_module.d.ts
    ├── mat.cpp
    ├── imgproc.cpp
    ├── geometry.cpp
    ├── calibration.cpp
    ├── async.cpp
    └── premake5.lua

demos/
├── vision/
│   ├── qjsfx.json
│   ├── main.js
│   ├── capture.js
│   ├── pipeline.js
│   ├── inspection.js
│   ├── measurement.js
│   ├── telemetry.js
│   └── ui.js
└── ar/
    ├── qjsfx.json
    ├── main.js
    ├── calibration.js
    ├── tracking.js
    ├── scene.js
    └── models/
```

Adapter cette organisation à l'architecture réelle de qjs-fx.

Placer ImageBuffer dans une couche commune minimale accessible au renderer et aux plugins, sans introduire OpenCV dans le cœur du moteur.

## 13. Tests et documentation

Créer des tests automatisés couvrant :

- Chargement des plugins.
- Compatibilité ABI.
- Résolution des imports.
- Plugins manquants.
- Gestion des dépendances.
- Création et destruction des ImageBuffer.
- Gestion des strides.
- Conversions de formats.
- Partage mémoire.
- Régions d'intérêt.
- Traitements OpenCV.
- Gestion des exceptions.
- Rechargements successifs de programmes.
- Nettoyage des ressources.
- Exécution multithread.
- Absence de fuites mémoire.

Prévoir une source vidéo synthétique et des images de référence afin de pouvoir exécuter les tests sans caméra physique.

Documenter :

- Le SDK de plugins.
- La création d'un plugin natif.
- Les contraintes ABI.
- Le système de compilation.
- La distribution des plugins.
- Les permissions.
- L'API Camera.
- L'API ImageBuffer.
- L'API OpenCV.
- La création de pipelines.
- Les exemples JavaScript.

Respecter les licences des bibliothèques externes et documenter les conditions de redistribution des dépendances.

## 14. Ordre d'implémentation

Procéder par étapes indépendantes, compilables et testables.

### Phase 1 — Infrastructure

- Analyser l'architecture existante.
- Définir le SDK de plugins.
- Implémenter le chargement dynamique.
- Créer un plugin minimal de test.
- Intégrer les plugins à l'outillage.

### Phase 2 — ImageBuffer

- Abstraction native des images.
- Gestion mémoire.
- TypedArray.
- Intégration WebGPU.

### Phase 3 — Camera

- Acquisition SDL3.
- Affichage vidéo.
- Gestion des périphériques.
- Mesures de performances.

### Phase 4 — OpenCV

- Intégration de core et imgproc.
- Classe Mat.
- Filtres essentiels.
- Détection de contours.
- Interopérabilité ImageBuffer.

### Phase 5 — Vision Studio

- Interface professionnelle.
- Acquisition en direct.
- Traitements interactifs.
- Inspection industrielle.
- Instrumentation.

### Phase 6 — Fonctionnalités avancées

- Traitements asynchrones.
- Éditeur nodal.
- Calibration.
- Réalité augmentée.
- Modules OpenCV supplémentaires.

## Résultat attendu

Obtenir une architecture de plugins natifs légère, robuste, extensible et correctement intégrée à qjs-fx.

La caméra et OpenCV doivent être les premières applications concrètes de cette architecture, sans que le système de plugins soit spécifiquement conçu autour de la vision.

Vision Studio doit devenir une véritable démonstration industrielle, utilisant une caméra réelle, des traitements OpenCV natifs et le rendu WebGPU de qjs-fx.

Privilégier la simplicité architecturale, les performances, la qualité du code, la cohérence des API et la gestion mémoire plutôt que l'accumulation de fonctionnalités.

Ne pas introduire de complexité prématurée. Ne pas inventer d'API existante. Ne pas déclarer une fonctionnalité terminée sans l'avoir compilée et testée.