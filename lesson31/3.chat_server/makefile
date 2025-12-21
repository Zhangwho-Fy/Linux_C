.PHONY:all
all:udpserver udpclient

udpclient:UdpClientMain.cc
	g++ -o $@ $^ -std=c++14 -lpthread
udpserver:UdpServerMain.cc
	g++ -o $@ $^ -std=c++14 -lpthread

.PHONY:clean
clean:
	rm -f udpclient udpserver