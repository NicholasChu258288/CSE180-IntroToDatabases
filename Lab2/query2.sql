SELECT DISTINCT c.playTitle, c.characterName
FROM Characters c
WHERE c.characterName IN 
    (SELECT r.characterName
     FROM Roles r
     WHERE r.actorID IN 
        (SELECT a.actorID
         FROM Actors a
         WHERE a.roleCount IS NOT NULL AND a.actorID IN 
            (SELECT p.personID
             FROM Persons p
             WHERE p.personAddress LIKE '% Street')
        )
    );