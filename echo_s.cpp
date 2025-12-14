// **************************************************************************************
// * Echo Strings (echo_s.cc)
// * -- Accepts TCP connections and then echos back each string sent.
// **************************************************************************************
#include "echo_s.h"
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/socket.h>
#include "logging.h"

// **************************************************************************************
// * processConnection()
// * - Handles reading the line from the network and sending it back to the client.
// * - Returns true if the client sends "QUIT" command, false if the client sends "CLOSE".
// **************************************************************************************
#define BUFFER_SIZE 1024

int processConnection(int sockFd) {

  DEBUG << "We have a connection on " << sockFd << ENDL;

  bool quitProgram = false;
  bool keepGoing = true;

      char buffer[BUFFER_SIZE];

  while (keepGoing) {

    //
    // Call read() call to get a buffer/line from the client.
      int bytesRead;



      //zero out the bufer
      bzero(buffer, BUFFER_SIZE);

      if ((bytesRead = read(sockFd, buffer, BUFFER_SIZE)) < 1) {
        if (bytesRead < 0) { //print the error
          ERROR << "error" << ENDL;
        }
        FATAL << "connection closed unexpectedly" << ENDL;
      }
      
      DEBUG << "Calling read(" << sockFd << ", " << &buffer << ", " << BUFFER_SIZE << ")" << ENDL;
      INFO << "Received " << bytesRead << " bytes, containing the string" << ENDL;
      INFO << "Hello World" << ENDL;
    // Hint - don't forget to zero out the buffer each time you use it.
    //

    //
    // Check for one of the commands
    //
    //compare the two strings one in buffer and the other is the string
      DEBUG << "Calling write(" << sockFd << ", " << &buffer << ", " << bytesRead << ")" << ENDL;
      DEBUG << "Wrote " << bytesRead << " back to client" << ENDL;
      
      if (strncmp(buffer, "CLOSE\n", bytesRead) == 0){
        INFO << "its the same" << ENDL;
        

        //leave the loop
        keepGoing = false;
        quitProgram = false;
        
      }

    //compare the two strings one in buffer and the other is the string
      else if (strncmp(buffer, "QUIT\n", bytesRead) == 0){
        INFO << "its the same" << ENDL;
        

        //leave the loop and quit the programsdssd
        quitProgram = true;
        keepGoing = false;
      }

    //
    // Call write() to send line back to the client.
    //
    else {
    int bytesWrite = 0;

      if ((bytesWrite = write(sockFd, buffer, bytesRead)) < 0) {
       ERROR << "error" << ENDL;

      
      }
    }
  }
  return quitProgram;
}
    


// **************************************************************************************
// * main()
// * - Sets up the sockets and accepts new connection until processConnection() returns 1
// **************************************************************************************

int main (int argc, char *argv[]) {

  // ********************************************************************
  // * Process the command line arguments
  // ********************************************************************
  int opt = 0;
  while ((opt = getopt(argc,argv,"d:")) != -1) {
    
    switch (opt) {
    case 'd':
      LOG_LEVEL = std::stoi(optarg);;
      break;
    case ':':
    case '?':
    default:
      std::cout << "useage: " << argv[0] << " -d <num>" << std::endl;
      exit(-1);
    }
  }

  // *******************************************************************
  // * Creating the inital socket is the same as in a client.
  // ********************************************************************
  int listenFd = -1;
  // Call socket() to create the socket you will use for lisening.
  listenFd = socket(AF_INET, SOCK_STREAM, 0);




  if (listenFd < 0){
    FATAL << "Socket cannot be created" << ENDL;
    exit(-1);
  }
  // ********************************************************************
  // * The bind() and calls take a structure that specifies the
  // * address to be used for the connection. On the cient it contains
  // * the address of the server to connect to. On the server it specifies
  // * which IP address and port to lisen for connections.
  // ********************************************************************
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));

  // *** assign 3 fields in the servadd struct sin_family, sin_addr.s_addr and sin_port
  // *** the value your port can be any value > 1024.
  
  //zero the whole thing
  bzero(&servaddr, sizeof(servaddr));

  //IPv4 Protocol Family
  servaddr.sin_family = AF_INET;

  //Let the system pick the IP address
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  //You pick a random high-numbered port
  #define PORT 7341
  servaddr.sin_port = htons(PORT);


  //spit out debug for socket
  DEBUG << "Calling Socket() assigned file descriptor " << listenFd << ENDL;

  int bind (int sockfd, const struct sockaddr *my_addr, socklen_t addrlen);

  // ********************************************************************
  // * Binding configures the socket with the parameters we have
  // * specified in the servaddr structure.  This step is implicit in
  // * the connect() call, but must be explicitly listed for servers.
  // ********************************************************************
  bool bindSuccesful = false;

  while (!bindSuccesful) {



    // ** Call bind()
    // You may have to call bind multiple times if another process is already using the port
    // your program selects.

    if (bind (listenFd, (sockaddr *) &servaddr, sizeof(servaddr)) == 0) {
      DEBUG << "Calling bind" << "(" << listenFd << ", " << (sockaddr *) &servaddr << ", " << sizeof(servaddr) << ")" << ENDL;


      //call the port
      INFO << "Using port " << PORT << ENDL;
      //std::cout << "bind() successful: " << std::endl;
      bindSuccesful = true;
    }

    else {
        int rnd = 1000 + (rand() % 10000);

        servaddr.sin_port = htons(rnd);
    }
  }
  // *** DON'T FORGET TO PRINT OUT WHAT PORT YOUR SERVER PICKED SO YOU KNOW HOW TO CONNECT.


  // ********************************************************************
  // * Setting the socket to the listening state is the second step
  // * needed to being accepting connections.  This creates a queue for
  // * connections and starts the kernel listening for connections.
  // ********************************************************************
  int listenQueueLength = 1;
  // ** Cal listen()
  DEBUG << "Calling listen" << "(" << listenFd << ", " << listenQueueLength << ")" << ENDL;

  if (listen(listenFd, listenQueueLength) < 0) { 

    FATAL << "listen() failed: " << strerror(errno) << ENDL;
    exit(-1);
  }
  // ********************************************************************
  // * The accept call will sleep, waiting for a connection.  When 
  // * a connection request comes in the accept() call creates a NEW
  // * socket with a new fd that will be used for the communication.
  // ********************************************************************
  bool quitProgram = false;
  while (!quitProgram) {
    int connFd = -1;

    // Call the accept() call to check the listening queue for connection requests.
    // If a client has already tried to connect accept() will complete the
    // connection and return a file descriptor that you can read from and
    // write to. If there is no connection waiting accept() will block and
    // not return until there is a connection.
    // ** call accept() 

    DEBUG << "Calling accept(" << listenFd << "NULL, NULL" << ")" << ENDL;

      if ((connFd = accept(listenFd, (sockaddr *) NULL, NULL)) < 0) {
        FATAL << "accept() failed: " << strerror(errno) << ENDL;

        quitProgram = true;
      }
    

    // Now we have a connection, so you can call processConnection() to do the work.
    quitProgram = processConnection(connFd);
   
    close(connFd);
  }

  close(listenFd);

}
