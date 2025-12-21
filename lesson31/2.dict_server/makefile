.PHONY:all
all:udpserver udpclient

udpclient:UdpClientMain.cc
	g++ -o $@ $^ -std=c++14
udpserver:UdpServerMain.cc
	g++ -o $@ $^ -std=c++14

.PHONY:clean
clean:
	rm -f udpclient udpserver