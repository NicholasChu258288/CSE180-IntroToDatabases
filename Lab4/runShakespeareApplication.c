/**
 * runShakespeareApplication skeleton, to be modified by students
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "libpq-fe.h"

/* These constants would normally be in a header file */
/* Maximum length of string used to submit a connection */
#define MAXCONNECTIONSTRINGSIZE 501
/* Maximum length of string used to submit a SQL statement */
#define MAXSQLSTATEMENTSTRINGSIZE 2001
/* Maximum length of string version of integer; you don't have to use a value this big */
#define  MAXNUMBERSTRINGSIZE        20


/* Exit with success after closing connection to the server
 *  and freeing memory that was used by the PGconn object.
 */
static void good_exit(PGconn *conn)
{
    PQfinish(conn);
    exit(EXIT_SUCCESS);
}

/* Exit with failure after closing connection to the server
 *  and freeing memory that was used by the PGconn object.
 */
static void bad_exit(PGconn *conn)
{
    PQfinish(conn);
    exit(EXIT_FAILURE);
}

/* The three C functions that for Lab4 should appear below.
 * Write those functions, as described in Lab4 Section 4 (and Section 5,
 * which describes the Stored Function used by the third C function).
 *
 * Write the tests of those function in main, as described in Section 6
 * of Lab4.
 *
 * You may use "helper" functions to avoid having to duplicate calls and
 * printing, if you'd like, but if Lab4 says do things in a function, do them
 * in that function, and if Lab4 says do things in main, do them in main,
 * possibly using a helper function, if you'd like.
 */

/* Function: countDifferentPlayCharacters:
 * ---------------------------------------
 * Parameters:  connection, and theActorID, which should be the ID of an actor.
 * Returns the number of different play characters which that actor has played,
 * if there is an actor corresponding to theActorID.
 * Returns -1 if no such actor.
 * bad_exit if SQL statement execution fails.
 */


int countDifferentPlayCharacters(PGconn *conn, int theActorID)
{
    /* Executing SQL statement:
     * BEGIN TRANSACTION ISOLATION LEVEL SERIALIZABLE;
     * SELECT actorid
     * FROM Actors;
     * SELECT actorid, COUNT(DISTINCT (playTitle,characterName))
     * FROM Roles
     * GROUP BY actorid;
     * COMMMIT;
     */

    // Begins transaction
    PGresult *res = PQexec(conn, "BEGIN TRANSACTION ISOLATION LEVEL SERIALIZABLE;");
    // Checks if SQL statement failed
    if (PQresultStatus(res) != PGRES_COMMAND_OK){
        printf("countDifferentPlayCharacters SQL statement failed\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    PQclear(res);

    // Values for iterating
    int returnVal = -1; // Default is -1, when no matching actorid is found 
    int n = 0; // Just used as default table size

    // First checking if actorid matching theActorID even exists, and first setting
    // returnVal to 0 which might get changed later if they have played characters in roles
    res = PQexec(conn, "SELECT actorid FROM Actors;");
    n = PQntuples(res);
    if (PQresultStatus(res) != PGRES_TUPLES_OK){
        printf("countDifferentPlayCharacters SQL statement failed\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    for (int j = 0; j < n; j++){
        if (theActorID == atoi(PQgetvalue(res,j,0))){
            returnVal = 0;
        }
    }
    PQclear(res);
    
    // Iterates through table returned by SQL statement to find actorID matching theActorID
    // and return the count of different play characters for said actor
    res = PQexec(conn, "SELECT actorid, COUNT(DISTINCT (playTitle,characterName)) FROM Roles GROUP BY actorid;");
    n = PQntuples(res);
    if (PQresultStatus(res) != PGRES_TUPLES_OK){
        printf("countDifferentPlayCharacters SQL statement failed\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    // Loop to find matching actor
    for (int j = 0; j < n; j++){
        if (theActorID == atoi(PQgetvalue(res,j,0))){
            returnVal = atoi(PQgetvalue(res,j,1));
        }

    }
    PQclear(res);

    // Ends transaction 
    res = PQexec(conn, "COMMIT;");
    // Checks if SQL statement failed
    if (PQresultStatus(res) != PGRES_COMMAND_OK){
        printf("countDifferentPlayCharacters SQL statement failed\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    PQclear(res);

    // Returns -1 if no actorid in table that matched with theActorID
    return returnVal;
}

/* Function: renameTheater:
 * ------------------------
 * Parameters:  connection, and character strings oldTheaterName and newTheaterName.
 * Updates the theaterName values for all theaters in Theaters which whose theaterName
 * was oldTheaterName to newTheaterName, and returns the number of addresses updates.
 *
 * If no theater names are updated (because no theaters have oldTheaterName as their
 * theaterName, return 0; that's not an error.
 *
 * If there are multiple theaters had oldTheaterName as their theaterName, then update
 * the theaterName for all of them, and return the number updated; that' also not an error.
 *
 * However, if there already was a theater whose name is newTheaterName, then return -1,
 * even if there aren't any theaters whose name is oldTheaterName.
 */

int renameTheater(PGconn *conn, char *oldTheaterName, char *newTheaterName)
{   
    /* BEGIN TRANSACTION ISOLATION LEVEL SERIALIZABLE;
     * SELECT theaterName
     * FROM Theaters;
     * UPDATE Theaters
     * SET theaterName = newTheaterName
     * WHERE theaterName = oldTheaterName; 
     * COMMIT;
     */

    //Begin transaction
    PGresult *res = PQexec(conn, "BEGIN TRANSACTION ISOLATION LEVEL SERIALIZABLE;");
    // Checks if SQL statement failed
    if (PQresultStatus(res) != PGRES_COMMAND_OK){
        printf("renameTheater SQL statement failed 1\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    PQclear(res);

    int returnVal = 0;
    int n = 0;

    //Looking if newTheaterName appears in theaters and returns -1 if it does appear
    res = PQexec(conn,"SELECT theaterName FROM Theaters;");
    n = PQntuples(res);
    if (PQresultStatus(res) != PGRES_TUPLES_OK){
        printf("renameTheater SQL statement failed 2\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    for (int j = 0; j < n; j++){
        if (newTheaterName == PQgetvalue(res,j,0)){
            returnVal = -1;
        }
    }
    PQclear(res);

    // Update the oldTheaterName's to newTheaterName's, then count number of newThaterNames to get the number of updates 
    if (returnVal != -1){
        char updateStatement[MAXSQLSTATEMENTSTRINGSIZE];
        sprintf(updateStatement, "UPDATE Theaters SET theaterName = '%s' WHERE theaterName = '%s';", newTheaterName, oldTheaterName);
        // "UPDATE Theaters SET theaterName = '%s' WHERE theaterName = '%s';", newTheaterName, oldTheaterName
        res = PQexec(conn, updateStatement);
        if (PQresultStatus(res) != PGRES_COMMAND_OK){
            printf("renameTheater SQL statement failed 3\n");
            PQclear(res);
            bad_exit(conn); //bad_exit when SQL statement execution fails
        }
        returnVal = atoi(PQcmdTuples(res));
        PQclear(res);
    }
   
    // End of transaction
    res = PQexec(conn, "COMMIT;");
    // Checks if SQL statement failed
    if (PQresultStatus(res) !=  PGRES_COMMAND_OK){
        printf("renameTheater SQL statement failed 4\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    PQclear(res);

    return returnVal;
}

/* Function: increaseSomeCastMemberSalaries:
 * -----------------------------------------
 * Parameters:  connection, a character string thePlayTitle, and integers theProductionNum and
 * maxDailyCost. thePlayTitle and theProductionNum should identify a production in Productions.
 *
 * increaseSomeCastMemberSalaries will try to increase the salaryPerDay of some cast members,
 * starting with those who have the lowest salaryPerDay, as described in Section 5 of the Lab4 pdf.
 *
 * However, the Total Daily Cost for this production, counting the theaterFeePerDay for the
 * production and the total salaryPerDay of all cast members should not be more than maxDailyCost.
 *
 * Executes by invoking a Stored Function, increaseSomeCastMemberSalariesFunction, which does
 * all of the work.
 *
 * Returns the new Total Daily Cost after any salaryPerDay increases have been applied.
 * However, if maxDailyCost is not postive, this function returns -1.
 *
 * And it is possible that Total Daily Cost already equals (or even if greater than) maxDailyCost.
 * That's not an error.  In that case, increaseSomeCastMemberSalaries changes no salaries, and
 * returns (the unchanged) Total Daily Cost.
 */

float increaseSomeCastMemberSalaries(PGconn *conn, char *playTitle, int theProductionNum, float maxDailyCost)
{
    // Begin transaction
    PGresult *res = PQexec(conn, "BEGIN TRANSACTION ISOLATION LEVEL SERIALIZABLE;");
    // Checks if SQL statement failed
    if (PQresultStatus(res) != PGRES_COMMAND_OK){
        printf("increaseSomeCastMemberSalaries SQL statement failed 1\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    PQclear(res);
    
    char increaseStatement[MAXSQLSTATEMENTSTRINGSIZE];
    sprintf(increaseStatement, "SELECT increaseSomeCastMemberSalariesFunction(\'%s\',%d,%.2f);", playTitle, theProductionNum, maxDailyCost);
    res = PQexec(conn, increaseStatement);
    if (PQresultStatus(res) != PGRES_TUPLES_OK){
        printf("increaseSomeCastMemberSalaries SQL statement failed 2\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    float returnVal = atof(PQgetvalue(res, 0, 0));
    PQclear(res);

    // End of transaction
    res = PQexec(conn, "COMMIT;");
    // Checks if SQL statement failed
    if (PQresultStatus(res) != PGRES_COMMAND_OK){
        printf("increaseSomeCastMemberSalaries SQL statement failed 3\n");
        PQclear(res);
        bad_exit(conn); //bad_exit when SQL statement execution fails
    }
    PQclear(res);

    return returnVal;
}

int main(int argc, char **argv)
{
    PGconn *conn;
    int theResult;

    if (argc != 3)
    {
        fprintf(stderr, "Usage: ./runHighwayApplication <username> <password>\n");
        exit(EXIT_FAILURE);
    }

    char *userID = argv[1];
    char *pwd = argv[2];

    char conninfo[MAXCONNECTIONSTRINGSIZE] = "host=cse180-db.lt.ucsc.edu user=";
    strcat(conninfo, userID);
    strcat(conninfo, " password=");
    strcat(conninfo, pwd);

    /* Make a connection to the database */
    conn = PQconnectdb(conninfo);

    /* Check to see if the database connection was successfully made. */
    if (PQstatus(conn) != CONNECTION_OK)
    {
        fprintf(stderr, "Connection to database failed: %s\n",
                PQerrorMessage(conn));
        bad_exit(conn);
    }
    
    /* Perform the calls to countDifferentPlayCharacters  listed in Section 6 of Lab4,
     * and print messages as described.
     */
    int countDPC;
    countDPC = countDifferentPlayCharacters(conn, 1);
    if (countDPC >= 0){
        printf("Number of different play characters for 1 is %d\n", countDPC);
    } 
    else if (countDPC == -1){
        printf("There is no actor whose actorID is 1\n");
    }
    
    countDPC = countDifferentPlayCharacters(conn, 2);
    if (countDPC >= 0){
        printf("Number of different play characters for 2 is %d\n", countDPC);
    } 
    else if (countDPC == -1){
        printf("There is no actor whose actorID is 2\n");
    }

    countDPC = countDifferentPlayCharacters(conn, 6);
    if (countDPC >= 0){
        printf("Number of different play characters for 6 is %d\n", countDPC);
    } 
    else if (countDPC == -1){
        printf("There is no actor whose actorID is 6\n");
    }

    countDPC = countDifferentPlayCharacters(conn, 7);
    if (countDPC >= 0){
        printf("Number of different play characters for 7 is %d\n", countDPC);
    } 
    else if (countDPC == -1){
        printf("There is no actor whose actorID is 7\n");
    }
    /* Extra newline for readability */
    printf("\n");

    
    /* Perform the calls to renameTheater  listed in Section 6 of Lab4,
     * and print messages as described.
     */
    int theatersRenamed;
    
    theatersRenamed = renameTheater(conn, "West End Theater", "Olivier Theatre");
    if (theatersRenamed >= 0){
        printf("%d theater names were renamed to Olivier Theatre by renameTheater\n", theatersRenamed);
    }
    else if (theatersRenamed == -1){
        printf("There already is a theater whose theaterName is Olivier Theatre\n");
    }

    theatersRenamed = renameTheater(conn, "Broadway Theater", "Sondheim Theater");
    if (theatersRenamed >= 0){
        printf("%d theater names were renamed to Sondheim Theater by renameTheater\n", theatersRenamed);
    }
    else if (theatersRenamed == -1){
        printf("There already is a theater whose theaterName is Sondheim Theater\n");
    }

    theatersRenamed = renameTheater(conn, "Booth Theater", "New Booth Theater");
    if (theatersRenamed >= 0){
        printf("%d theater names were renamed to New Booth Theater by renameTheater\n", theatersRenamed);
    }
    else if (theatersRenamed == -1){
        printf("There already is a theater whose theaterName is New Booth Theater\n");
    }
    
    /* Extra newline for readability */
    printf("\n");

    
    /* Perform the calls to increaseSomeCastMemberSalaries  listed in Section 6 of Lab4,
     * and print messages as described.
     * You may use helper functions to do this, if you want.
     */
    float iSCMSreturnVal;
    iSCMSreturnVal = increaseSomeCastMemberSalaries(conn, "Romeo and Juliet", 1, 2000.00);
    printf("Total Daily Cost for 'Romeo and Juliet', 1 is now %.2f\n", iSCMSreturnVal);

    iSCMSreturnVal = increaseSomeCastMemberSalaries(conn, "Macbeth", 1, 990.00);
    printf("Total Daily Cost for 'Macbeth', 1 is now %.2f\n", iSCMSreturnVal);

    iSCMSreturnVal = increaseSomeCastMemberSalaries(conn, "The Merry Wives of Windsor", 1, 1125.00);
    printf("Total Daily Cost for 'The Merry Wives of Windsor', 1 is now %.2f\n", iSCMSreturnVal);

    iSCMSreturnVal = increaseSomeCastMemberSalaries(conn, "A Midsummer Nights Dream", 1, 1100.00);
    printf("Total Daily Cost for 'A Midsummer Nights Dream', 1 is now %.2f\n", iSCMSreturnVal);

    iSCMSreturnVal = increaseSomeCastMemberSalaries(conn, "Henry IV, Part 1", 1, 1060.00);
    printf("Total Daily Cost for 'Henry IV, Part 1', 1 is now %.2f\n", iSCMSreturnVal);

    iSCMSreturnVal = increaseSomeCastMemberSalaries(conn, "Hamlet", 1, 730.00);
    printf("Total Daily Cost for 'Hamlet', 1 is now %.2f\n", iSCMSreturnVal);


    good_exit(conn);
    return 0;
}
