# qjs-fx — Signature des exécutables et des plugins

Idée née de la discussion du 2026-12-14 sur les permissions des plugins
(`.claude/notes/plugins.md`). Remise à plus tard (décision du 2026-12-14).

## Le constat

- Le paquet d'un jeu (ajouté à la fin de l'exe, ou `.qjspkg`) est une archive ;
  son `manifest.json`, qui porte la section `desktop` (permissions), s'y
  modifie comme n'importe quel fichier.
- Le `buildId` du manifeste (sha256 du bytecode, `tool/js/build.js`) identifie
  le paquet ; il n'est pas vérifié au chargement et rien n'est signé.
- Les permissions protègent l'utilisateur contre le programme, pas contre
  quelqu'un qui peut écrire dans les fichiers du programme : celui-là remplace
  l'exe ou une DLL de `plugins/` directement.

## L'idée

Garantir l'intégrité d'un jeu distribué (exe, paquet, DLL des plugins) par une
signature dont un pirate n'a pas la clé : sous Windows, Authenticode pour l'exe
et les DLL. Une empreinte des DLL dans le manifeste ne suffit pas seule : le
pirate la recalculerait.

## Points à étudier

- Authenticode ajoute son certificat en fin d'exe, après notre paquet ; le
  player cherche la fin de l'archive en remontant depuis la fin du fichier
  (`common/runtime/package.cpp`) : vérifier qu'il la trouve encore, et que la
  signature couvre bien le paquet.
- Vérifier ou non la signature des DLL au chargement (`WinVerifyTrust`).
- L'équivalent sous Linux, le jour du portage.
