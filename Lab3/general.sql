ALTER TABLE Productions
    ADD CONSTRAINT productionDatesOkay CHECK (productionStartDate <= productionEndDate);

ALTER TABLE ShakespearePlays
    ADD CONSTRAINT legalCategory CHECK
        (category = 'C' OR category = 'T' OR category = 'H' OR category IS NULL);

-- If isActorEquity is NULL then equiityJoinDate also is NULL
-- IF p THEN q is logically equivalent to NOT p OR q
ALTER TABLE Actors
    ADD CONSTRAINT actorsEquityNull CHECK (isactorsequity IS NOT NULL OR equityJoinDate IS NULL);
