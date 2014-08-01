#!/bin/sh
DIR=$(dirname "$0")
CMDS=$(sqlite3 ${DIR}/quest_index.db "select 'delete from  ' || name || ';' from sqlite_master where type = 'table';")
sqlite3 ${DIR}/quest_index.db "${CMDS}"
rm -rf ${DIR}/quests/*
