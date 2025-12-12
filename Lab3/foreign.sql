-- RESTRICT is default, which causes reject.

-- theaterID in Productions must also appear as primary key in Theaters
-- If a tuple in Theaters is deleted, and it is still in Productions it should be rejected
-- If the theater tuple is updated the corresponding one in productions should be set to NULL
ALTER TABLE Productions
    ADD CONSTRAINT TheaterIdFK FOREIGN KEY (theaterID) REFERENCES Theaters(theaterID)
    ON UPDATE SET NULL;

-- directorID in Productions must also appear as a primary key, personID, in the Persons table
-- If a tuple in Persons is deleted then the directorID in Productions should be set to NULL
-- If the personID is Persons is updated then all directorID should be updated in Productions table
ALTER TABLE Productions
    ADD CONSTRAINT DirectorIDFK FOREIGN KEY (directorID) REFERENCES Persons(personID)
    ON DELETE SET NULL
    ON UPDATE CASCADE;

-- (playTitle, characterName) that appears in a Roles row must also appear in the Characters table
-- as a Primary Key (playTitle, characterName)
-- Any updates or deletions that occur in Characters should be rejected
ALTER TABLE Roles
    ADD CONSTRAINT RolesFK FOREIGN KEY (playTitle, characterName) REFERENCES Characters(playTitle, characterName);