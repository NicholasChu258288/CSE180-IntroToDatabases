-- Foreign Key constraints unit tests:
-- Test for theaterID foreign key constraints
INSERT INTO Productions(playTitle, productionNum, directorID, theaterID, productionStartDate, productionEndDate)
VALUES ('Hamlet', 2, 258, 1, '2023-07-29', '2023-07-30');

-- Test for directorID foreign key constraints
INSERT INTO Productions(playTitle, productionNum, directorID, theaterID, productionStartDate, productionEndDate)
VALUES ('Hamlet', 3, 2, 258, '2023-07-29', '2023-07-30');

-- Test for (playTitle, characterName) foreign key constraints
INSERT INTO Roles(playTitle, productionNum, actorID, characterName)
VALUES ('Hamlet', 1, 1, 'FakeCharacter');


-- General constraints unit tests:
-- 1. productionDatesOkay
--  Meets Contraint
UPDATE Productions
    SET productionStartDate = '2023-07-31', productionEndDate = '2023-08-01' 
    WHERE playTitle = 'Hamlet' AND productionNum = 1;
--  Violates Constraint
UPDATE Productions
    SET productionStartDate = '2023-08-01', productionEndDate = '2023-07-31'
    WHERE playTitle = 'Hamlet' AND productionNum = 1;

-- 2. legalCategory
--  Meets Contraint
UPDATE ShakespearePlays
    SET category = 'H'
    WHERE playTitle = 'Julius Caesar';
--  Violates Constraint
UPDATE ShakespearePlays
    SET category = 'Z'
    WHERE playTitle = 'Julius Caesar';

-- 3. actorsEquityNull
--  Meets Contraint
UPDATE Actors
    SET isActorsEquity = NULL
    WHERE equityJoinDate IS NULL;
--  Violates Constraint
UPDATE Actors
    SET isActorsEquity = NULL
    WHERE equityJoinDate IS NOT NULL;
