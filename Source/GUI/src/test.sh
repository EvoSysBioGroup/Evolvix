#need to start the redis server before the evolvix server

killall redis-server evolvix_server >> /dev/null 2>&1

nohup redis-server --unixsocket /tmp/redis.sock >> /dev/null 2>&1 &
if [ $(ps -A | grep -c redis-server) == 0 ]; then
	echo "Could not start the redis-server";
	exit 1;
fi

dir=$(find . -name "evolvix_server" -type d)
pushd $dir >> /dev/null

# Destroy the DB
sqlite3 quest_index.db -cmd "DROP TABLE Quests" < quest_index.sql

nohup ./evolvix_server > evolvix_server_log.txt 2>&1 &
if [ $(ps -A | grep -c evolvix_server) == 0 ]; then
	echo "Could not start the evolvix_server";
	exit 1;
fi
popd >> /dev/null

ctest "$@"
killall evolvix_server
killall redis-server
