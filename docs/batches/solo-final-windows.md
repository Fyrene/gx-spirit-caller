# Recette solo sur Windows x64

À effectuer sur PC physique. Le test sous Wine ne couvre ni les pilotes ni la mise à l’échelle de Windows.

1. Copier `gx-duel.exe` dans un dossier de test avec les ressources EUR locales déjà préparées `duel-records.bin`, `pc-scripts.bin` (GXS6 complet avec générique) et `sfx.bin`. Garder la ROM et les sauvegardes originales à part. Utiliser une copie de sauvegarde brute de 262 144 octets. Vérifier le SHA-256 du programme avec `Get-FileHash .\gx-duel.exe`. Le résultat attendu est `341bfbb47bde6508d7384055b4ffcf83f1649cfcf0e2df3ccc13743667a77f80`.
2. Dans PowerShell, depuis ce dossier, utiliser des chemins de sortie encore inexistants. Adapter les noms des deux fichiers locaux en entrée.

```powershell
.\gx-duel.exe --play .\jeu-eur.nds .\essai-01.bin .\copie.bin
```

3. Vérifier titre, Continuer, dortoir et carte. Les flèches déplacent, Z valide, X annule, Entrée et Retour arrière correspondent à Start et Select. W/Q et S/A correspondent à R/L et X/Y. Vérifier au clavier puis à la souris les quatre coins et le centre du LCD inférieur, le glisser, le relâchement hors fenêtre et Alt+Tab. Répéter à 100 % et 125 % après redémarrage du jeu. La fenêtre fixe de 512 × 768 ne propose pas de redimensionnement libre.
4. Essayer courrier, boutique, éditeur, puzzle et un duel jusqu’au retour sur la carte. Vérifier les animations et l’absence de touche bloquée, de coupure sonore ou de canal manquant au casque. Noter le périphérique et sa fréquence. Vérifier aussi un lancement sans sortie audio disponible.
5. Sauvegarder au lit, attendre le retour au menu puis quitter avec Échap. Relancer avec le fichier produit et une sortie neuve.

```powershell
.\gx-duel.exe --play .\jeu-eur.nds .\essai-02.bin .\essai-01.bin
```

6. Comparer chapitre, DP, deck et équipement après reprise. Si une récompense est obtenue, relever le donneur et le nom de l’objet, l’équiper au vestiaire et répéter la sauvegarde et la reprise. Si le tournoi est gagné, vérifier générique, écriture finale, titre, Continuer et post-fin sur une nouvelle copie.

Consigner version Windows, DPI, périphérique, empreintes des fichiers, scène et commande du premier problème. Une défaite ou une victoire sans remise laisse le parcours correspondant ouvert.
