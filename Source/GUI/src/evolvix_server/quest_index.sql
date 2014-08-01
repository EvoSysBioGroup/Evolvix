-- Table: Quests
CREATE TABLE Quests ( 
    ReadKey          CHAR( 26 )       PRIMARY KEY
                                      NOT NULL
                                      UNIQUE,
    WriteKey         CHAR( 26 )       NOT NULL
                                      UNIQUE,
    UserName         VARCHAR( 50 )    NOT NULL,
    QuestName        VARCHAR( 100 )   NOT NULL,
    TimeCreated      DATETIME         NOT NULL,
    TimeLastModified DATETIME         NOT NULL,
    Dir             VARCHAR( 1000 )  NOT NULL
                                      UNIQUE 
);


-- Table: Runs
CREATE TABLE Runs ( 
    RunID     INTEGER          PRIMARY KEY,
    ReadKey   CHAR( 26 )       NOT NULL,
    StartTime DATETIME         NOT NULL,
    StopTime  DATETIME,
    Success   BOOLEAN,
    Running   BOOLEAN          NOT NULL,
    FOREIGN KEY(ReadKey) REFERENCES Quests(ReadKey)
);
