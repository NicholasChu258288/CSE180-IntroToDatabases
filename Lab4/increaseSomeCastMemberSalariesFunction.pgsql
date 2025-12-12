CREATE OR REPLACE FUNCTION 
increaseSomeCastMemberSalariesFunction(thePlayTitle VARCHAR(40), 
               theProdNum INTEGER, maxDailyCost NUMERIC(7,2)) 
RETURNS NUMERIC(7,2) AS $$
    
    --Variables:
    DECLARE prodCheck INTEGER;
    
    DECLARE dailyTheaterFee NUMERIC(7,2);
    DECLARE dailySalary NUMERIC(7,2);
    DECLARE TotalDailyCost NUMERIC(7,2);

    DECLARE actorIDToIncrease INTEGER;
    DECLARE actorSalary NUMERIC(5,2);

    DECLARE increaseSalaryCursor CURSOR FOR
            SELECT actorID, salaryPerDay
            FROM CastMembers c
            WHERE c.playTitle = thePlayTitle AND c.productionNum = theProdNum
            ORDER BY salaryPerDay;

    BEGIN
        
        -- Checks maxDailyCost is not negative, and returns -1 if it is
        IF maxDailyCost <= 0 THEN RETURN -1;
        END IF;

        -- Checks if (thePlayTitle,theProdNum) exists in Productions and returns -2 if isn't
        prodCheck := (SELECT COUNT(*) FROM Productions WHERE playTitle = thePlayTitle AND productionNum = theProdNum);
        IF prodCheck = 0 THEN RETURN -2;
        END IF;

        -- Gets TotalDailyCost before increasing salary
        dailyTheaterFee := (SELECT t.theaterFeePerDay FROM Theaters t WHERE t.theaterID IN 
        (SELECT p.theaterid FROM Productions p
         WHERE p.productionNum = theProdNum AND playTitle = thePlayTitle));
        dailySalary := (SELECT SUM(c.salaryPerDay) FROM CastMembers c WHERE c.playTitle = thePlayTitle AND c.productionNum = theProdNum);
        TotalDailyCost := dailyTheaterFee + dailySalary;

        -- Returns TotalDailyCost if it already exceeds the value for maxDailyCost
        IF maxDailyCost < TotalDailyCost THEN RETURN TotalDailyCost;
        END IF;

        -- Otherwise if maxDailyCost is greater than TotalDailyCost then can afford to increase salaries
        OPEN increaseSalaryCursor;

        LOOP

        FETCH increaseSalaryCursor INTO actorIDToIncrease, actorSalary;

        EXIT WHEN NOT FOUND OR TotalDailyCost >= maxDailyCost;
        
        CASE
            WHEN actorSalary <= 50 AND TotalDailyCost + 6.00 <= maxDailyCost THEN
              TotalDailyCost := TotalDailyCost + 6.00;
              UPDATE CastMembers
              SET salaryPerDay = actorSalary + 6.00
              WHERE actorID = actorIDToIncrease 
               AND playTitle = thePlayTitle
               AND productionNum = theProdNum; 
            WHEN actorSalary > 50 AND actorSalary <= 100 AND (TotalDailyCost + 8.50) <= maxDailyCost THEN
              TotalDailyCost := TotalDailyCost + 8.50;
              UPDATE CastMembers
              SET salaryPerDay = actorSalary + 8.50
              WHERE actorID = actorIDToIncrease
               AND playTitle = thePlayTitle
               AND productionNum = theProdNum;
            WHEN actorSalary > 100 AND actorSalary <= 200 AND (TotalDailyCost + 10.00) <= maxDailyCost THEN
              TotalDailyCost := TotalDailyCost + 10.00;
              UPDATE CastMembers
              SET salaryPerDay = actorSalary + 10.00
              WHERE actorID = actorIDToIncrease
               AND playTitle = thePlayTitle
               AND productionNum = theProdNum;
            ELSE
             EXIT;
        END CASE;

        END LOOP;

        CLOSE increaseSalaryCursor;

        RETURN TotalDailyCost;

    END;

$$ LANGUAGE plpgsql;