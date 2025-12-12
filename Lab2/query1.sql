SELECT DISTINCT personName, birthDate
FROM Persons p
WHERE p.birthDate < '1999-06-01' AND p.personID IN 
    (SELECT a.actorID 
     FROM Actors a
     WHERE a.isActorsEquity = false AND EXISTS
     (SELECT c.actorID
      FROM CastMembers c
      WHERE c.actorID = a.actorID))
ORDER BY birthDate DESC, personName ASC;