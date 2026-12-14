all:
	g++ -std=c++17 -o raft_state_machine src/node.cpp -lstdc++fs

install:
	cp raft_state_machine /usr/local/bin/

clean:
	rm -f raft_state_machine
