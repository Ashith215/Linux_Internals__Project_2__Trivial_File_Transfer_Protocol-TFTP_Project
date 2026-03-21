/*
 *      Name            :       Ashith P Amin
 *
 *      Date            :       21 / 02 / 2026
 *
 *      Description     :       Trivial File Transfer Protocol (TFTP) Project
 *
 *                              Steps:
 *
 *                              ~ Client and Server: (operations)
 *
 *
 *                              Client operations:
 *                              1. connect.
 *                              2. disconnect.
 *                              3. get.
 *                              4. put.
 *                              5. mode.
 *                              6. exit.
 *
 *
 *                              1. connect:
 *
 *                              -> Attempting to connect to the server while already connected, then prints error message.
 *                              -> Attempting to connect to the server while it is not running, then prints error message.
 *                              -> And if not connected, asks user for ip address to connect.
 *                              -> Then validates ip address.
 *                              -> Validation:
 *                                      => If IP address contains other than digits or dots, then it is invalid.
 *                                      => If an IP address segment has more than one digit, any leading zero makes it an invalid IP address.
 *                                      => If an IP address does not contain exactly 3 dots, it is an invalid IP address.
 *                                      => If IP address start or end with dot, then it is invalid.
 *                                      => If IP address contains more than one dots consecutively, then it is invalid.
 *                                      => If any IP address segment is outside the range 0–255("0.0.0.0" to "255.255.255.255"), then IP address is invalid.
 *                              -> If all validation is true then connect request is sent to server.
 *                              -> If server responds to request send, then connected to server message is printed.
 *                              -> Else if even after 3 seconds server doesn't respond, then error message is printed and back to menu.
 *
 *
 *                              2. disconnect:
 *
 *                              -> If not connected to server, then error message is printed.
 *                              -> If connected to server, then the client is disconnected from server and back to menu.
 *
 *
 *                              3. get:
 *
 *                              -> If not connected to server, then prints error.
 *                              -> If connected to server, then asks user to enter file name to download from server.
 *                              -> Read Request (RRQ), mode and file name is sent to server.
 *                              -> Validation of file present or not in server:
 *                                      => If file is not present in server directory, then ERROR - opcode is sent back to client.
 *                                      => And error message is printed and back to menu..
 *                                      => And if file present and then also file read permission should be there.
 *                                      => Then if both are present, then Acknowledgement(ACK - opcode) is sent to client.
 *                              -> If ACK - opcode received in client and then in client directory, if file is not present.
 *                              -> Then is created first with "0644" - default permission then opened in write mode.
 *                              -> Or if present in client directory with write permission, then directly opened in write mode.
 *                              -> If file is present with no write permission, then file permission changed to "0644"-default permission.
 *                              -> If file is present with some content in it, then the file contents are cleared for overwriting.
 *                              -> Then mode is checked, if mode is "octet":
 *                                      => Then 1 byte each is received from server then written to file in client.
 *                                      => Then acknowledgement(ACK - opcode) is sent to server after each 1 byte data is received till end of file.
 *                                      => Then in server if received ACK - opcode, then 1 byte of data is read from file.
 *                                      => And then along with read data from file also DATA - opcode is sent to client.
 *                                      => And then same above process is repeated till all file data is send from server to client.
 *                              -> If mode is "normal" or "netascii":
 *                                      => Then 512 bytes are received from server till data is less then 512.
 *                                      => For each 512 or less bytes of data, acknowledgement(ACK) is sent to server.
 *                                      => Then in server if received ACK - opcode, then depending on mode of client the number of bytes are read from file.
 *                                      => And in server while reading data from file, if mode of client is netascii then next to '\n' '\r' is added.
 *                                      => Because of this, while writing in client the cursor moves down to next line (since '\n').
 *                                      => And then moves to the beginning of that new line(since '\r').
 *                                      => And then along with read data from file also DATA - opcode is sent to client.
 *                                      => And then same above process is repeated till all file data is send from server to client.
 *                              -> Then if file download from server to client is success, then success message is printed and back to menu.
 *                              -> Else error message is printed and back to menu.
 *
 *
 *                              4. put:
 *
 *                              -> If not connected to server, then error message is printed.
 *                              -> If connected too server, then asks user to enter file name to upload to server.
 *                              -> Then entered file is validated:
 *                                      => file present or not in client directory.
 *                                      => And if file present, then file read permission should be there.
 *                              -> If any one validation is false, then error message is printed and back to menu.
 *                              -> Else if valid, then Write Request (WRQ - opcode), mode and file name is sent from client to server.
 *                              -> And if WRQ - opcode is received in server, then acknowledge(ACK - opcode) is sent from server to client.
 *                              -> And in server, if file present with write mode, then file is directly opened in write mode.
 *                              -> If file present with no write permission, then file mode is changed to "0644" - default permission.
 *                              -> Or if file is not present, then first file is created with "0644" - default permission and then opened in write mode.
 *                              -> If ACK - opcode is received from server to client.
 *                              -> Then mode is checked, if mode is "octet":
 *                                      => 1 byte of data is read from file in client.
 *                                      => Then along with read 1 byte of data from file also DATA - opcode is sent to server one by one till end of file.
 *                                      => Then in server, if DATA - opcode is received from client then 1 byte of data is written to file in server.
 *                                      => Then acknowledgement (ACK - opcode) is sent from server to client.
 *                                      => And if ACK - opcode is received in client from server, then next 1 byte of data is read.
 *                                      => Then above steps are repeated till all data is send from client to server.
 *                              -> If mode is "normal" or "netascii":
 *                                      => 512 bytes of data is read from file in client.
 *                                      => If mode of client is netascii, then next to '\n' '\r' is added while reading 512 bytes of data.
 *                                      => Because of this, while writing in server the cursor moves down to next line (since '\n').
 *                                      => And then moves to the beginning of that new line (since '\r').
 *                                      => Then along with read 512 bytes of data, also DATA - opcode is sent to server one by one till end of file.
 *                                      => Then in server, if DATA - opcode is received from client then 512 bytes of data is written to file in server.
 *                                      => Then acknowledgement (ACK - opcode) is sent from server to client.
 *                                      => And if ACK - opcode is received in client from server, then next 512 bytes of data is read.
 *                                      => Then above steps are repeated till all data is send from client to server.
 *                              -> Then if file upload from client to server is success, then success message is printed else error message is printed.
 *
 *
 *                              5. mode:
 *
 *                              -> "normal" / "octet" / "netascii", from these any one mode can be choosen.
 *                              -> Asks user for mode to enter.
 *                              -> Validates entered mode, entered mode should one of 3 from above mentioned.
 *                              -> If valid, mode is changed, else error message is printed and back to menu.
 *
 *
 *                              6. exit:
 *
 *                              -> If connected to server, then first client is disconnected from server and then terminates(exits).
 *                              -> If not connected to server, then directly terminates the program(exits).
 *
 *
 *
 *                              -> If any other than 6 operation name is entered, then error is printed.
 *
 *
 */







#include "tftp.h"


// function prototypes of function definitions in this file.

void handle_client(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet);
int validate_file_present_or_not(tftp_packet *packet);


int main() 
{
    int sockfd;
    struct sockaddr_in server_addr, client_addr;   // Structures to store address and port details for server and client.
    memset(&server_addr, 0, sizeof(server_addr));  // Initialize server structure
    memset(&client_addr, 0, sizeof(client_addr));  // Initialize client structure
    
    socklen_t client_len = sizeof(client_addr);	   // Stores the size of client address structure.
    
    tftp_packet packet;				   // structure to store opcode and request, data_packet, ack_packet, error_packet sructures. 

    // Create UDP socket
	sockfd = socket(AF_INET, SOCK_DGRAM, 0);

	if(sockfd == -1)	// if socket creation fails.
	{
		perror("socket");
		return -1;
	}

    // Set up server address
   	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(PORT);
	server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Bind the socket
  	bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    printf("TFTP Server listening on port %d...\n", PORT);

    // Main loop to handle incoming requests
    while(1) 
    {
    	memset(&packet, 0, sizeof(packet));  // Initialize packet structure

	// receives packet from client.
        int n = recvfrom(sockfd, &packet, sizeof(packet), 0, (struct sockaddr *)&client_addr, &client_len);
        if (n < 0) 	
	{
            perror("Receive failed or timeout occurred");
            continue;
        }


	// handle client function is called.
	
        handle_client(sockfd, client_addr, client_len, &packet);
    }

    close(sockfd);	// socket file descriptor is closed. 
    return 0;
}


// handle client function definition.

void handle_client(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet) 
{
	uint16_t opcode = ntohs(packet->opcode);	// Converts opcode from network byte order to host byte order and stores to opcode.
	if(opcode == 0)					// if opcode is 0.
	{
		packet->opcode = htons(ACK);		// Converts ACK to network byte order and stores to opcode before sending to client.
		
		// send opcode ACK to client (for conforming client connected to server).
		sendto(sockfd, packet, sizeof(*packet), 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
	}
	else if(opcode == RRQ)				// if opcode is RRQ.
	{
		// validate file is present or not function is called.
		if(validate_file_present_or_not(packet) != ERROR)
		{
			packet->opcode = htons(ACK);	// Converts ACK to network byte order and stores to opcode before sending to client.
		}
		else
		{
			packet->opcode = htons(ERROR);	// Converts ERROR to network byte order and stores to opcode before sending to client.
		}
		// send opcode ACK / ERROR to client.
		sendto(sockfd, packet, sizeof(*packet), 0, (struct sockaddr *)&client_addr, sizeof(client_addr));

		if(ntohs(packet->opcode) == ACK)	// if opcode is ACK.
		{
			// send file function is called.
			send_file(sockfd, client_addr, client_len, packet);
		}
	}
	else if(opcode == WRQ)				// if opcode is WRQ.
	{
		packet->opcode = htons(ACK);		// Converts ACK to network byte order and stores to opcode before sending to client.

		// send ACK to client.
		sendto(sockfd, packet, sizeof(*packet), 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
		
		// receive file function is called.
		receive_file(sockfd, client_addr, client_len, packet);	
	}
    // Extract the TFTP operation (read or write) from the received packet
    // and call send_file or receive_file accordingly

    // opcode == WRQ
    /*
     	-> validate the filename.
	-> send the ack to client, opcode = ack.
	-> call receive_file().
    */
}


// validate file present or not function definition.

int validate_file_present_or_not(tftp_packet *packet)
{
        int fd = open(packet->body.request.filename, O_RDONLY);		// file opened in read only mode.

        if(fd == -1)
        {
                if(errno == ENOENT)					// if file not present in server directory.
                {
			strcpy(packet->body.error_packet.error_msg, "Error: File doesn't exist in server\n");
                }
                else if(errno == EACCES)				// if file is present and has no read permission.
                {
			strcpy(packet->body.error_packet.error_msg, "Error: File in server doesn't have read permission\n");
                }
                return ERROR;						// return ERROR.
        }
        close(fd);							// close file descriptor.

        return 0;							// return 0 if no error.
}



