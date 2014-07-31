#!/bin/sh
CMDS=$(sqlite3 quest_index.db "select 'delete from  ' || name || ';' from sqlite_master where type = 'table';")
sqlite3 quest_index.db "${CMDS}"
rm -rf quests/*
