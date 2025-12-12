DROP SCHEMA Lab1 CASCADE;
CREATE SCHEMA Lab1;

CREATE TABLE Persons (
    personID INT,
    personName VARCHAR(40),
    personAddress VARCHAR(60),
    birthDate DATE,
    PRIMARY KEY (personID)
);

CREATE TABLE Actors (
    actorID INT,
    isActorEquity BOOLEAN,
    equityJoinDate DATE,
    roleCount INT,
    PRIMARY KEY (actorID),
    FOREIGN KEY (actorID) REFERENCES Persons(personID)
);

CREATE TABLE ShakespearePlays (
    playTitle VARCHAR (40),
    yearWritten INT,
    category CHAR(1),
    PRIMARY KEY (playTitle)
);

CREATE TABLE Characters (
    playTitle VARCHAR (40),
    characterName VARCHAR (40),
    PRIMARY KEY (playTitle, characterName),
    FOREIGN KEY (playTitle) REFERENCES ShakespearePlays
);

CREATE TABLE Theaters (
    theaterID INT,
    theaterName VARCHAR(40),
    theaterAddress VARCHAR(60),
    theaterFeePerDay NUMERIC(6,2),
    PRIMARY KEY (theaterID)
);                                

CREATE TABLE Productions(
    playTitle VARCHAR(40),
    productionNum INT,
    directorID INT,
    theaterID INT,
    productionStartDate DATE,
    productionEndDate DATE,
    PRIMARY KEY (playTitle, productionNum),
    FOREIGN KEY (playTitle) REFERENCES ShakespearePlays,
    FOREIGN KEY (directorID) REFERENCES Persons(personID),
    FOREIGN KEY (theaterID) REFERENCES Theaters
);

CREATE TABLE CastMembers (
    playTitle VARCHAR(40),
    productionNum INT,
    actorID INT,
    salaryPerDay NUMERIC(5,2),
    applausePosition INT,
    PRIMARY KEY (playTitle, productionNum, actorID),
    FOREIGN KEY (playTitle, productionNum) REFERENCES Productions,
    FOREIGN KEY (actorID) REFERENCES Actors
);

CREATE TABLE Roles (
    playTitle VARCHAR(40),
    productionNum INT,
    actorID INT,
    characterName VARCHAR(40),
    PRIMARY KEY (playTitle, productionNum, actorID, characterName),
    FOREIGN KEY (playTitle, productionNum, actorID) REFERENCES CastMembers,
    FOREIGN KEY (playTitle, characterName) REFERENCES Characters
);