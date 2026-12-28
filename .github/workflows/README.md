# PAMA VOX 0.1 - prototype source

**Statut : configuration JUCE corrigée, compilation non exécutée dans cet environnement (CMake et JUCE absents), non validé en DAW.** Ce projet est une base de plugin VST3/AU, pas encore un produit professionnel fini.

## Architecture
- `PluginProcessor` : flux audio mono/stéréo, passe-haut, compresseur, saturation douce, delay, réverbération, limitation simple par écrêtage et paramètres persistants.
- `PluginEditor` : interface orange/blanc redimensionnable, potentiomètres et bouton de réglages heuristiques.
- `AudioProcessorValueTreeState` : paramètres et restauration dans le projet hôte.

## Important : limitations honnêtes
Le bouton AI AUTO MIX applique un **preset heuristique sans analyse vocale**. Il est étiqueté PRESET pour éviter toute confusion. La limitation par écrêtage n'est **pas** un limiteur true-peak. L'EQ 6 bandes, le de-esser, le noise cleaner, le LUFS, les modes AI, le mastering vocal, les presets utilisateur, les indicateurs, la synchronisation tempo, l'undo/redo et les tests DAW ne sont **pas implémentés**. Le delay et la reverb sont basiques. Les transitions de certains paramètres DSP ne sont pas lissées. Les coefficients du filtre sont recalculés dans le thread audio et doivent être optimisés avant une publication. Ne pas utiliser ce prototype pour une livraison critique.

## Compilation Windows
Installer Visual Studio 2022 avec outils C++, CMake >= 3.22 et JUCE compatible. Installer JUCE via CMake ou définir `CMAKE_PREFIX_PATH` vers son installation.
`cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH="C:/JUCE/install"`
`cmake --build build --config Release`

## Compilation macOS
Installer Xcode, CMake >= 3.22 et JUCE. Puis :
`cmake -S . -B build -DCMAKE_PREFIX_PATH=/chemin/JUCE/install`
`cmake --build build --config Release`
Pour une build universelle, configurer CMAKE_OSX_ARCHITECTURES=arm64;x86_64 (avec guillemets dans le shell).

## Installation
Après compilation, utiliser le script d'installation fourni :
- Windows : `.\install_plugin.ps1` (système) ou `.\install_plugin.ps1 -UserInstall` (utilisateur).
- macOS : `sh install_plugin.sh build system` (système) ou `sh install_plugin.sh build user` (utilisateur).
Puis relancer le scan des plugins du DAW. Sur macOS, le bundle `.component` sert à Logic Pro.

## Validation requise
Compiler, vérifier les bus mono/stéréo, quatre fréquences d'échantillonnage, automation, sérialisation, absence de NaN, latence, CPU, pluginval et les hôtes ciblés. Aucun de ces tests n'a été effectué ici.

## Licence
JUCE est une dépendance externe non incluse. Vérifier les conditions de licence JUCE applicables avant distribution commerciale. Le code original de ce prototype est fourni comme base de développement, sans garantie.

## Corrections de la révision 0.1.1
- Génération de `JuceHeader.h` par `juce_generate_juce_header`.
- Delay préparé pour deux canaux même si le bus hôte est mono.
- Taille maximale du delay bornée pour 96 kHz.
- Correction de la comparaison de balise XML pour la restauration.
- Coefficients de filtre partagés et alloués en `prepareToPlay`, plutôt qu'une nouvelle allocation à chaque bloc.
- Aucun binaire n'est inclus : **la compilation reste à effectuer sur une machine avec JUCE et CMake**.

### Vérification manuelle suggérée
Après configuration CMake, compiler la cible `PAMAVOX_VST3` (et `PAMAVOX_AU` sur macOS). Utiliser `pluginval` et un DAW pour vérifier les cas mono/stéréo et les paramètres.

## Installation de JUCE
Consulter `INSTALLER_JUCE.md` pour Windows, macOS, compilation et dépannage.

## Compilation GitHub sans coder
Voir `GUIDE_GITHUB_DEBUTANT.md`. Le workflow `.github/workflows/compiler.yml` télécharge JUCE et essaie de compiler Windows et macOS. **Non exécuté sur GitHub à ce stade.**
