# Rencontres après migration sur 0fa037

La reprise de la sauvegarde du jour 3 (génération 4, p1195) avec les
27 600 entrées de p1216 a révélé une divergence à l’image 1 525 sur Linux.
Le script passait à 6 au lieu de 5. Les cinq duels manquaient et le solde
restait à 424 DP au lieu de 2 870. Le même parcours à 36f123785 reproduit
le journal et la sauvegarde archivés.

Dans le nouveau DuelistState, le bit de visite locale porte le nom
talkedHere. Le champ met à l’offset 0x0c appartient à l’historique.
Ov011_MeetPerson et StoryEvent_HandleMeeting utilisent maintenant le bit
local pour la lecture et la remise à zéro, comme les sources amont.
Le contrôle du champ garde son oracle binaire à l’offset 8, masque 0x100.

Linux et Win64 sous Wine isolé du réseau retrouvent le journal (hors CRLF)
et les 262 144 octets de la génération 5. Le contrôle review_story_fields
passe sur les deux cibles pour 256 motifs de sauvegarde et 95 duellistes.
Les résultats accélérés des combats de p1216 restent ceux du témoin.
