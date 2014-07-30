#!/usr/bin/env bash
spinner()
{
  local pid=$!
  local spinstr='|/-\'
  while [ "$(ps a | awk '{print $1}' | grep $pid)" ]; do
    local temp=${spinstr#?}
    sleep 0.15
    printf "%c" "$spinstr"
    local spinstr=$temp${spinstr%"$temp"}
    printf "\b"
  done
}

if [ $EUID != 0 ]; then
    sudo "$0"
    exit $?
fi

(
	set -e
	if [ "$(which python)" == "" ]
	then
		echo "Could not find the python executable"
		exit 1
	fi
	#need this to use add-apt-repository
	apt-get install -y python-software-properties &> bootstrap.log

	# Add repos for gcc-4.9 && node.js
	echo "Adding repository for gcc-4.9"
	add-apt-repository -y ppa:ubuntu-toolchain-r/test &> bootstrap.log
	echo "Adding repository for node.js"
	apt-add-repository -y ppa:chris-lea/node.js &> bootstrap.log
	echo "Updating repositories"
	apt-get update &> bootstrap.log

	#need gcc >=4.9
	echo "Installing C++ build tools"
	{
		apt-get install -y build-essential cmake python-dev g++-4.9 gcc-4.9 sqlite3 libsqlite3-dev
		update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-4.9 60 --slave /usr/bin/g++ g++ /usr/bin/g++-4.9
		update-alternatives --config gcc
	} &> bootstrap.log

	#node
	echo "Installing Node.js"
	apt-get install -y nodejs &> bootstrap.log

	#ZMQ
	echo "Installing ZeroMQ libs"
	if [[ ! -f "/usr/local/lib/libzmq.a" ]]; then
		{
			wget http://download.zeromq.org/zeromq-4.0.4.tar.gz
			tar -xzf zeromq*.gz
			rm zeromq*.gz
			cd zeromq*
			./configure CXX=g++ CXXFLAGS="-std=c++11"
			make
			make install
			cd ..
			rm -rf zeromq*
		} &> bootstrap.log
	fi

	npm install -g jshint &> bootstrap.log

	echo "Installing vim plugins"
	{
		#install vundle
		if [[ ! -d ~/.vim/bundle/vundle ]]; then
			git clone https://github.com/gmarik/vundle.git ~/.vim/bundle/vundle
		fi

		#copy vim config files
		cp ./vim_config/.vimrc ~/
		mkdir -p ~/.vim/colors/
		cp ./vim_config/distinguished.vim ~/.vim/colors/

		#need to run before we install the bundles
		vim +BundleInstall +qall

		#install tern
		pushd $(pwd)
		cd ~/.vim/bundle/tern_for_vim
		npm install
		popd

		#install YouCompleteMe
		if [[ ! -f .ycm_installed ]]; then
			pushd $(pwd)
			cd ~/.vim/bundle/YouCompleteMe
			./install.sh --clang-completer
			popd
			touch .ycm_installed
		fi
	} &> bootstrap.log

	#redis
	echo "Installing Redis"
	{
		if [[ $(which redis-cli) == "" ]]; then
			wget http://download.redis.io/releases/redis-2.8.9.tar.gz
			tar xzf redis-2.8.9.tar.gz
			cd redis-2.8.9
			make
			make install
			cd ..
			rm -rf redis*
		fi
		#hiredis
		if [[ ! -f /usr/local/lib/libhiredis.a ]]; then
			git clone https://github.com/redis/hiredis.git
			cd hiredis*
			make
			make install
			cd ..
			rm -rf hiredis*
		fi
	} &> bootstrap.log

	#boost
	echo "Installing Boost"
	apt-get install -y libboost1.55-all-dev &> bootstrap.log

	#protocol buffers
	echo "Installing Protocol Buffers libs"
	if [[ $(which protoc) == "" ]]; then
		{
			wget https://protobuf.googlecode.com/files/protobuf-2.5.0.tar.gz
			tar -xzf protobuf*.gz
			cd protobuf-2.5.0
			./configure && make && make install
			cd ..
			rm -rf protobuf*
		} &> bootstrap.log
	fi

	#node_modules
	echo "Installing Node dependencies"
	{
		pushd src/evolvix_gui >> /dev/null
		npm install
		popd >> /dev/null
	} &> bootstrap.log

	rm bootstrap.log
) & spinner
