-- caculatedRoleCount: number of appearances of a particular actorID in Roles

-- reportedRoleCount: roleCount of each actorID in Actors table

CREATE VIEW MisreportedActorsView AS
    SELECT a.actorID, COUNT(r.actorID) AS calculatedRoleCount, a.roleCount AS reportedRoleCount
    FROM Roles r, Actors a
    WHERE a.actorID = r.actorID
    GROUP BY a.actorID
    HAVING (COUNT(r.actorID) - a.roleCount >= 2) OR (a.roleCount - COUNT(r.actorID) >= 2); 
