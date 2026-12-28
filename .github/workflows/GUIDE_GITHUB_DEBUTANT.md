# PAMA VOX : GitHub compile pour vous (sans programmer)

1. Aller sur https://github.com/signup pour créer un compte si nécessaire.
2. Aller sur https://github.com/new ; donner au dépôt le nom `PAMA-VOX`, choisir **Private** pour ne pas publier votre code, puis cliquer **Create repository**.
3. Télécharger `PAMA_VOX_GITHUB_PRET.zip` et le **décompresser** sur votre ordinateur. **Ne pas envoyer seulement le ZIP** : GitHub doit voir les fichiers.
4. Dans le dépôt GitHub, cliquer **Add file > Upload files**. Glisser le **contenu** du dossier décompressé (le `CMakeLists.txt`, le dossier `Source`, etc.), en conservant les dossiers. Puis cliquer **Commit changes**.
5. **Important :** GitHub doit aussi contenir `.github/workflows/compiler.yml`. Sur certains systèmes, le dossier `.github` est masqué. Si ce fichier n'a pas été envoyé, sur GitHub cliquer **Add file > Create new file**, nommer `.github/workflows/compiler.yml`, copier le contenu du fichier local `compiler.yml` et valider.
6. Ouvrir l'onglet **Actions**, sélectionner **Compiler PAMA VOX VST3**, cliquer **Run workflow** puis **Run workflow**. Un envoi sur `main` peut aussi déclencher le workflow.
7. Si la compilation réussit (icône verte), ouvrir l'exécution et chercher **Artifacts** : télécharger `PAMA-VOX-Windows-VST3` pour Windows ou `PAMA-VOX-macOS-VST3` pour Mac.
8. Décompresser l'artifact téléchargé. Installer le bundle `.vst3` dans le dossier VST3 de votre système et rescanner les plugins dans FL Studio.

**Si une croix rouge apparaît :** cliquer sur l'exécution, puis sur `compiler`, puis sur l'étape rouge et copier le message d'erreur. La compilation n'a pas encore été testée ; une erreur C++ reste possible.

**Sécurité et licences :** GitHub Actions télécharge JUCE au moment de la compilation. Vérifier les conditions de licence JUCE avant distribution commerciale. Un dépôt privé évite de publier les sources, mais les règles de GitHub et JUCE s'appliquent toujours.
