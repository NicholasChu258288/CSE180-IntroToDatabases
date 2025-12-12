START TRANSACTION ISOLATION LEVEL SERIALIZABLE; --Starts a serializable transaction

-- If primary key exists as a tuple in CastMembers 
UPDATE CastMembers c
    SET applausePosition = cd.applausePosition, salaryPerDay = c.salaryPerDay + cd.salaryPerDayDelta
    FROM CastMemberDeltas cd
    WHERE (cd.playTitle, cd.productionNum, cd.actorID) = (c.playTitle, c.productionNum, c.actorID);

-- If primary key is not a tuple in CastMembers table:
-- Insert it into CastMembers using
-- corresponding values from CastMemberDeltas
INSERT INTO CastMembers(playTitle, productionNum, actorID, salaryPerDay, applausePosition)
    SELECT cd.playTitle, cd.productionNum, cd.actorID, cd.salaryPerDayDelta, cd.applausePosition
    FROM CastMemberDeltas cd
    WHERE (cd.playTitle, cd.productionNum, cd.actorID) NOT IN (
        SELECT c.playTitle, c.productionNum, c.actorID
        FROM CastMembers c
    );


COMMIT; -- Transaction ran successfully