-- Table: Quests
CREATE TABLE Quests ( 
    ReadKey          CHAR( 26 )       PRIMARY KEY
                                      NOT NULL
                                      UNIQUE,
    WriteKey         CHAR( 26 )       NOT NULL
                                      UNIQUE,
    UserName         VARCHAR( 50 )    NOT NULL,
    QuestName        VARCHAR( 100 )   NOT NULL,
    TimeCreated      DATETIME         NOT NULL
                                      DEFAULT (datetime('now','localtime')),
    TimeLastModified DATETIME         NOT NULL
                                      DEFAULT (datetime('now','localtime')),
    Dir             VARCHAR( 1000 )  NOT NULL
                                      UNIQUE 
);


-- Table: Runs
CREATE TABLE Runs ( 
    RunID     INTEGER          PRIMARY KEY,
    ReadKey   CHAR( 26 )       NOT NULL,
    StartTime DATETIME         NOT NULL
                               DEFAULT (datetime('now','localtime')),
    StopTime  DATETIME         DEFAULT NULL,
    Success   BOOLEAN          DEFAULT NULL,
    Running   BOOLEAN          NOT NULL
                               DEFAULT TRUE,
    FOREIGN KEY(ReadKey) REFERENCES Quests(ReadKey)
);
