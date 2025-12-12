SELECT DISTINCT p.playTitle, p.theaterID
FROM Productions p
WHERE p.productionNum >= 1 AND NOT EXISTS
 (SELECT * 
  FROM Productions p1
  WHERE p1.theaterID <> p.theaterID AND p1.playTitle = p.playTitle);