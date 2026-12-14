# qjs-fx — FFI : appeler des bibliothèques C depuis JavaScript

Idée née de la discussion du 2026-12-14 sur les plugins et OpenCV
(`ideas/vision.md`, `.claude/notes/plugins.md`). Écartée pour OpenCV, gardée
pour plus tard. La règle « fonctions natives : toujours par jsbind » admet une
exception pour FFI, si un jour il sert (accord du 2026-12-14).

## Principe

Un module du moteur (à la manière de `Deno.dlopen` ou `bun:ffi`) qui charge
une bibliothèque dynamique et appelle ses fonctions C par leur nom, avec des
signatures déclarées en JavaScript. Le plugin devient une DLL C plus une
bibliothèque JS (`.qjslib`) qui offre l'API agréable et porte les `.d.ts`.

## Ce que ça apporterait

- Aucune exposition de QuickJS au code natif : pas de table de fonctions ni
  de version d'ABI liée à `quickjs.h`.
- Générique : n'importe quelle bibliothèque C devient utilisable sans
  recompiler le moteur.
- `FinalizationRegistry` existe dans le moteur (`builtins/weakref.c`) : un
  objet natif oublié peut être libéré.
- Le coût d'un appel (quelques centaines de nanosecondes) est négligeable
  face à un traitement d'image.

## Ce que ça coûterait

- FFI n'appelle que du C : pour une bibliothèque C++ (OpenCV 4 n'a plus d'API
  C, OpenCV 5 l'a retirée), il faut quand même un raccord C écrit à la main.
- Chaque signature est écrite deux fois (C et déclaration JS) ; une erreur de
  type plante le programme au lieu de lever une exception.
- Une dépendance : libffi (à télécharger) ou un répartiteur maison limité à
  quelques signatures ; libffi gère aussi la convention d'appel de Linux.
- Une permission à prévoir (comme `--allow-ffi` chez Deno) : FFI permet
  d'appeler n'importe quel code natif.
- Les rappels depuis des threads natifs sont dangereux ; les pointeurs vers
  la mémoire des `ArrayBuffer` doivent rester valides pendant l'appel.

## Quand y revenir

Pour une bibliothèque C simple (pas C++), sans traitement lourd ni thread,
qu'on voudrait utiliser sans écrire de plugin.
