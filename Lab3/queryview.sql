-- EquityMiscountsQuery 1:
SELECT a.isActorsEquity, Count(*) AS theCount
FROM Actors a, MisreportedActorsView m
WHERE a.actorID = m.actorID
GROUP BY a.isActorsEquity;

-- Result of EquityMiscountsQuery 1:
-- isactorsequity | thecount
-- ---------------+----------
--                |        1
-- f              |        1
-- t              |        2

-- Delete statements:
DELETE FROM Roles
WHERE playTitle = 'A Midsummer Nights Dream' 
AND productionNum = 1
AND actorID = 1
AND characterName = 'Titania';

DELETE FROM Roles
WHERE playTitle = 'Macbeth'
AND productionNum = 1
AND actorID = 3
AND characterName = 'Macbeth';

-- EquityMiscountsQuery 2:
SELECT a.isActorsEquity, Count(*) AS theCount
FROM Actors a, MisreportedActorsView m
WHERE a.actorID = m.actorID
GROUP BY a.isActorsEquity;

-- Result of EquityMiscountsQuery 2:
-- isactorsequity | thecount
------------------+----------
--                |        1
-- t              |        2