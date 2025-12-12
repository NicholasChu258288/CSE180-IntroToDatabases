SELECT DISTINCT p.playTitle AS theTitle, p.productionNum AS theNum, p.productionStartDate AS theStartDate, p.productionEndDate AS theEndDate
FROM Productions p, CastMembers c
WHERE p.playTitle = c.playTitle AND p.productionNum = c.productionNum AND c.applausePosition IS NOT NULL AND EXISTS  
    (SELECT *
     FROM CastMembers c1
     WHERE c1.applausePosition IS NOT NULL AND c1.applausePosition = c.applausePosition AND c1.actorID <> c.actorID AND c1.productionNum = c.productionNum AND c1.playTitle = c.playTitle);