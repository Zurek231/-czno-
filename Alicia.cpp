#include<iostream>
#include<sys/socket.h>
#include<sys/types.h>
#include<netinet/in.h>
#include<arpa/inet.h>
#include<unistd.h>
#include<cstring>
#include<netdb.h>
#include<thread>
#include<vector>

using namespace std;

class Client{
	public:

	int clientSocket;
	string host;
	string svc;
};

vector<Client> clients;

int main(){
	int lis = socket(AF_INET , SOCK_STREAM , 0);

	sockaddr_in hint;
	hint.sin_family = AF_INET;
	hint.sin_port = htons(50000);
	inet_pton(AF_INET , "0.0.0.0" , &hint.sin_addr);

	bind(lis , (sockaddr*)&hint , sizeof(hint));

	listen(lis , SOMAXCONN);

	while(true){


		sockaddr_in client;
		socklen_t clientSize = sizeof(client);

		char host[NI_MAXHOST];
		char svc[NI_MAXSERV];

		int clientSocket=accept(lis , (sockaddr*)&client , &clientSize);

		memset(host , 0 , NI_MAXHOST);
		memset(svc , 0 , NI_MAXSERV);

		getnameinfo((sockaddr*)&client , sizeof(client) , host , NI_MAXHOST , svc , NI_MAXSERV , 0);

		Client c;
		c.clientSocket = clientSocket;
		c.host=host;
		c.svc=svc;

		clients.push_back(c);

		cout<<"Client: "<<c.clientSocket<<"\nIp: "<<c.host<<"\nSerwis: "<<c.svc<<endl;

		cout<<"Liczba klientów: "<<clients.size()<<endl;
	}

	close(lis);

	return 69;
}
