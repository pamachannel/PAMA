# Installation de JUCE et compilation de PAMA VOX

## Prérequis
- Windows : Visual Studio 2022 avec la charge de travail « Développement Desktop en C++ », Git et CMake >= 3.22.
- macOS : Xcode, outils de ligne de commande, Git et CMake >= 3.22.
- Vérifier : `git --version` et `cmake --version`.

## Windows (PowerShell)
1. Installer les prérequis ci-dessus.
2. Cloner JUCE :

```powershell
git clone https://github.com/juce-framework/JUCE.git C:/JUCE
cmake -S C:/JUCE -B C:/JUCE/cmake-build-install -G "Visual Studio 17 2022" -A x64 -DCMAKE_INSTALL_PREFIX=C:/JUCE/install
cmake --build C:/JUCE/cmake-build-install --config Release --target install
```

3. Ouvrir PowerShell dans le dossier contenant `CMakeLists.txt` de PAMA VOX :

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_PREFIX_PATH=C:/JUCE/install
cmake --build build --config Release --target PAMAVOX_VST3
```

## macOS (Terminal)
1. Installer Xcode et ses outils de ligne de commande : `xcode-select --install`.
2. Installer Git et CMake si nécessaire.
3. Cloner et installer JUCE :

```bash
git clone https://github.com/juce-framework/JUCE.git "$HOME/JUCE"
cmake -S "$HOME/JUCE" -B "$HOME/JUCE/cmake-build-install" -DCMAKE_INSTALL_PREFIX="$HOME/JUCE/install"
cmake --build "$HOME/JUCE/cmake-build-install" --config Release --target install
```

4. Dans le dossier du projet PAMA VOX :

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$HOME/JUCE/install"
cmake --build build --config Release --target PAMAVOX_VST3
```

Pour construire aussi Audio Unit sur macOS, utiliser la cible `PAMAVOX_AU`.

## Installation du plugin
- **Windows, script recommandé :** depuis PowerShell, exécuter `.\install_plugin.ps1` pour l'installation système ou `.\install_plugin.ps1 -UserInstall` pour l'installation utilisateur.
- Chemins Windows : `C:\Program Files\Common Files\VST3` pour l'installation système ou `%LOCALAPPDATA%\Programs\Common\VST3` pour l'installation utilisateur.
- **Windows, désinstallation :** `.\install_plugin.ps1 -Uninstall` ou `.\install_plugin.ps1 -UserInstall -Uninstall`.
- **macOS, script recommandé :** exécuter `sh install_plugin.sh build system` pour l'installation système ou `sh install_plugin.sh build user` pour l'installation utilisateur. Une demande d'identifiant administrateur peut être nécessaire pour `/Library`.
- **macOS, désinstallation :** `sh install_plugin.sh build system uninstall` ou `sh install_plugin.sh build user uninstall`.
- Après installation, lancer une recherche de nouveaux plugins dans FL Studio, Logic ou l'hôte cible.
- Les scripts détectent automatiquement les bundles sous `build/PAMAVOX_artefacts` et utilisent le bundle le plus récent.

## Dépannage
- `Could not find JUCEConfig.cmake` : vérifier `CMAKE_PREFIX_PATH` et que l'installation de JUCE a réussi.
- `cmake: command not found` : installer CMake et vérifier le PATH.
- `No CMAKE_CXX_COMPILER` : installer Visual Studio C++ ou Xcode et relancer CMake.
- Si la compilation C++ échoue, conserver le journal d'erreurs ; ce prototype n'a pas encore été validé par compilation.

## Sources
- https://github.com/juce-framework/JUCE
- https://github.com/juce-framework/JUCE/blob/master/docs/CMake%20API.md

**Statut : instructions ajoutées, mais compilation et validation DAW non exécutées.**
