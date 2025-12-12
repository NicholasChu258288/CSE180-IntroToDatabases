SELECT t.theaterName
FROM Theaters t
WHERE t.theaterFeePerDay < 100.00 AND EXISTS
    (SELECT p.productionNum
     FROM Productions p
     WHERE p.theaterID = t.theaterID AND p.directorID = 11 AND EXISTS 
     (SELECT c.characterName
      FROM Characters c
      WHERE c.playTitle = p.playTitle AND c.characterName LIKE 'C%')) 
    AND t.theaterID NOT IN 
    (SELECT p1.theaterID
     FROM Productions p1 
     WHERE p1.theaterID = t.theaterID AND EXISTS 
     (SELECT *
      FROM CastMembers c1
      WHERE c1.playTitle = p1.playTitle AND c1.productionNum = p1.productionNum AND c1.salaryPerDay > 56.78));