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
#include "tftp_client.h"

// global variables can be used in this file only.
int connect_flag = 0;
int req_block_no = 0; 


int main() 
{
    char command[256];
    tftp_client_t client;		 // Structure to store address and port details for client.
    memset(&client, 0, sizeof(client));  // Initialize client structure
    client.server_len = sizeof(client.server_addr);	// Stores the size of client address structure.

    tftp_packet packet;			 // structure to store opcode and request, data_packet, ack_packet, error_packet sructures.
    memset(&packet, 0, sizeof(packet));  // Initialize packet structure
    strcpy(packet.body.request.mode, "normal");	// default mode is set to normal.

    // Main loop for command-line interface
    while(1) 
    {
	    printf("1. connect\n2. disconnect\n3. get\n4. put\n5. mode\n6. exit\n");
	    printf("Enter any one of the above command to perform particular operation.\n");
	    printf("tftp> ");
	    fgets(command, sizeof(command), stdin);	// gets input from user till '\n'.

            // Remove newline character
            command[strcspn(command, "\n")] = 0;	// updated '\n' to '\0'.

	    printf("\n");

            // Process the command
            process_command(&client, command, &packet);	// process command function is called.

	    printf("\n");
    }

    return 0;
}

// Function to process commands
void process_command(tftp_client_t *client, char *command, tftp_packet *packet) 
{
	if(strcmp(command, "connect") == 0)		// if command is connect.
	{
		if(connect_flag == 0)			// if not connect to server.
		{
			printf("Enter the IP address to connect> ");
			fgets(client->server_ip, sizeof(client->server_ip), stdin);	// input from user.

			client->server_ip[strcspn(client->server_ip, "\n")] = 0;	// updates '\n' to '\0'.
	
			printf("\n");
			if(validate_ip_address(client->server_ip) != ERROR)		// validate ip address function is called.
			{
				// connect to server function is called.
				connect_to_server(client, client->server_ip, PORT, packet);	// if ip address is valid, then connect to server.
			}
			else									// if ip address in not valid, then print error message.
			{
				printf("Error: Invalid IP Address.\nusage: Enter IP address ranging from \"0.0.0.0\" to \"255.255.255.255\"\n");
			}
		}
		else					// if already connected to server.
		{
			printf("Aready connected to server. Disconnect the server to connect to new server\n");	
		}
	}
	else if(strcmp(command, "put") == 0)		// if command is put.
	{
		if(connect_flag == 1)			// if connected to server.
		{
			printf("Enter the file name to upload file to server> ");
			fgets(packet->body.request.filename, sizeof(packet->body.request.filename), stdin);	// input from user.

			packet->body.request.filename[strcspn(packet->body.request.filename, "\n")] = 0;	// updates '\n' to '\0'.

			// validate file present or not function is called.
			if(validate_file_present_or_not(packet->body.request.filename) != ERROR)	// if valid.
			{
				// put file function is called.
				put_file(client, packet); 
			}
		}
		else					// if not connected to server, then print error message.
		{
			printf("Error: Not connected to server, so cannot perform \"put\" operation\n");
		}
	}
	else if(strcmp(command, "get") == 0)		// if command is get.
	{
		if(connect_flag == 1)			// if connected to server.
		{
			printf("Enter the file name to download file from server> ");
			fgets(packet->body.request.filename, sizeof(packet->body.request.filename), stdin);	// input from user.

			packet->body.request.filename[strcspn(packet->body.request.filename, "\n")] = 0;	// updates '\n' to '\0'.	

			// get file function is called.
			get_file(client, packet); 
		}
		else					// if not connected to server.
		{
			printf("Error: Not connected to server, so cannot perform \"get\" operation\n");
		}
	}
	else if(strcmp(command, "mode") == 0)		// if command is mode.
	{
		printf("Current mode: %s\n", packet->body.request.mode);
		printf("1. normal\n2. octet\n3. netascii\n");
		printf("Enter any one of the above mode to set to that mode -\n");
		char temp_mode[10];
		printf("Enter the new mode: ");
		fgets(temp_mode, sizeof(temp_mode), stdin);	// input from user.

		temp_mode[strcspn(temp_mode, "\n")] = 0;	// updates '\n' to '\0'.

		// if entered mode is normal or octet or netascii.
		if(strcmp(temp_mode, "normal") == 0 || strcmp(temp_mode, "octet") == 0 || strcmp(temp_mode, "netascii") == 0)
		{
			strcpy(packet->body.request.mode, temp_mode);		// copy new mode to packet structure member mode. 
			printf("New mode - \"%s\" successfully updated\n", packet->body.request.mode);
		}
		else						// if entered new mode is not valid, then print error.
		{
			printf("Error: Entered new mode \"%s\" is invalid\nUsage: \"normal\" / \"octet\" / \"netascii\"\n", temp_mode);
		}
	}
	else if(strcmp(command, "exit") == 0)			// if mode is exit.
	{
		if(connect_flag == 1)				// if connected to server, then disconnect.
		{
			disconnect(client);
		}
		printf("Existing...\n\n");	
		exit(0);					// terminate the client program.
	}
	else if(strcmp(command, "disconnect") == 0)		// if mode is disconnect.
	{
		if(connect_flag == 1)				// if connected to server, then disconnect.
		{
			disconnect(client);
		}
		else						// if not connected to server, then print error message.
		{
			printf("Error: Not connected to server\n");
		}
	}
	else							// if command entered is not valid, then print error message.
	{
		printf("Error: Invalid command\n");
	}

	// if cmd is connect
	/*
		-> get ip from user, validate it.
		-> Connect to server().
	*/   
	// if cmd is put
	/*
		-> get a filename from user, validate.
		-> present, put_file().
	*/
	// if cmd is mode
	/*
	 	-> read a input string from user, "octet", "netascii".
		-> validate and update mode.
	*/
}

// This function is to initialize socket with given server IP, no packets sent to server in this function
void connect_to_server(tftp_client_t *client, char *ip, int port, tftp_packet *packet) 
{
    // Create UDP socket
	client->sockfd = socket(AF_INET, SOCK_DGRAM, 0);

        if(client->sockfd == -1)	// if socket creation fails.
        {
           	perror("socket");
                return;
        }

	// Set up server address
        client->server_addr.sin_family = AF_INET;
        client->server_addr.sin_port = htons(port);
        client->server_addr.sin_addr.s_addr = inet_addr(ip);

	struct timeval timeout;		// structure timeval declare.
       	timeout.tv_sec = TIMEOUT_SEC;	// Sets timeout duration to 3 seconds.
	timeout.tv_usec = 0;		// Sets additional timeout to 0.
	
	// Sets the receive timeout option on the socket.
	if(setsockopt(client->sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0)
	{
    		perror("setsockopt");	// if failed.
	}

	packet->opcode = htons(0);	// Converts 0 to network byte order and stores to opcode before sending to server.
        printf("connecting request sending........\n");

	// send 0 opcode to server.
        sendto(client->sockfd, packet, sizeof(*packet), 0, (struct sockaddr *)&client->server_addr, sizeof(client->server_addr));
        
	// recieve ACK opcode from server. 
        int n = recvfrom(client->sockfd, packet, BUFFER_SIZE, 0, (struct sockaddr *)&client->server_addr, &client->server_len);


        if(ntohs(packet->opcode) == ACK)	// if opcode received from server is ACK.
        {
          	connect_flag = 1;
		packet->opcode = htons(0);	// Converts 0 to network byte order and stores to opcode.
                printf("Connected to server successfully\n");
       	}
        else if(n < 0)				// if no packet is received from server.
        {
            	printf("Error: Unable to connect to server\n");
		close(client->sockfd);		// close socket file descriptor.
        }
}

// put file function definition.
void put_file(tftp_client_t *client, tftp_packet *packet) 
{
	// send request function is called.
	send_request(client->sockfd, client->server_addr, WRQ, packet);

	// receive request function is called.
	receive_request(client, packet);

	// if opcode received from server is ACK.
	if(ntohs(packet->opcode) == ACK)
	{
		// send file function is called.
		send_file(client->sockfd, client->server_addr, client->server_len, packet);
	}
	else	// if opcode ACK is not received.
	{
		printf("Server returned error\n");
	}

    // Send WRQ request and send file
    // recv the ack
    // call send_file()

}

// get file function definition.
void get_file(tftp_client_t *client, tftp_packet *packet) 
{
    // Send RRQ and recive file 

	// send request function is called.
	send_request(client->sockfd, client->server_addr, RRQ, packet);
  
	// receive file function is called.
	receive_request(client, packet);

	// if opcode received from server is ERROR.
	if(ntohs(packet->opcode) == ERROR)
	{
		printf("%s\n", packet->body.error_packet.error_msg);
	}
	else	// if opcode ERROR is not received.
	{
		// receive file function is called.
		receive_file(client->sockfd, client->server_addr, client->server_len, packet);
	}
}

// disconnect function definition.
void disconnect(tftp_client_t *client) 
{
    // close fd
    	printf("Disconnected from \"%s\" server successfully\n", client->server_ip);
	connect_flag = 0;
 	close(client->sockfd);  	// close socket file descriptor.
}


// send request function definition.
void send_request(int sockfd, struct sockaddr_in server_addr, int opcode, tftp_packet *packet)
{
        packet->opcode = htons(opcode);	// Converts opcode to network byte order and stores to opcode before sending to server.

	// send opcode to server.
        sendto(sockfd, packet, sizeof(*packet), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
}


// receive request function definition.
void receive_request(tftp_client_t *client, tftp_packet *packet)
{
	// receive opcode from server.
        recvfrom(client->sockfd, packet, BUFFER_SIZE, 0, (struct sockaddr *)&client->server_addr, &client->server_len);
}



// validate ip address function definition.
int validate_ip_address(char *ip_addr)
{
	int len = strlen(ip_addr);	// length of ip address string excluding null character.
	if(len < 7 || len > 15)		// if length is less than 7 or greater than 15.
	{
		if(len == 0)		// if len is zero, print error.
		{
			printf("Error: No IP Address is entered\n");
		}
		return ERROR;		// retun ERROR.
	}
	int i = 0;
	int dots = 0;
	int dot_flag = 0;
	int digit_count = 0;
	int digit = 0;
	while(ip_addr[i] != '\0')
	{
		if((ip_addr[i] >= '0' && ip_addr[i] <= '9') || ip_addr[i] == '.')	// if character is digit or dot.
		{
			if(ip_addr[i] == '.')						// if character is dot.
			{
				if(dot_flag == 1)					// if previous character is not dot.
				{
					digit_count = 0;
					digit = 0;
					dots++;
					dot_flag = 0;
				}
				else							// if previous character is dot.
				{
					if(i == 0)					// if first character of string is dot, print error message.
					{
						printf("Error: IP Address must not start with dot.\n");
					}
					else						// if previous and current character is dot, print error message.
					{
						printf("Error: Dots must not be repeated one after another\n");
					}
					return ERROR;					// return error.
				}

				if(ip_addr[i + 1] == '\0')				// if character is null character, print error message.
				{
					printf("Error: IP Address must not end with dot\n");
					return ERROR;					// return ERROR.
				}
			}
			else								// if character is digit.
			{
				dot_flag = 1;
				digit_count++;
				if(digit_count == 1)					// first digit of digits before or after dot.
				{
					digit = ip_addr[i] - '0';			// update digit.
				}
				else							// not first digit of digits.
				{
					if(digit_count == 2 && digit == 0)		// if 2 digits are there and first digit is zero, then error.
					{
						printf("Error: For IP Address digits are more than one, then zero's at start is invalid\n");
						return ERROR;				// return ERROR.
					}
					digit = (digit * 10) + (ip_addr[i] - '0');	// update digit.
				}

				if(digit_count > 0 && digit_count < 4)			// if less than 4 and greater than 0 digits are there.
                                {
                                    	if(!(digit >= 0 && digit <= 255))		// if digits arrange is not from 0 to 255, print error.
                                       	{
                                           	printf("Error: IP address digits are not within the range of 0 to 255\n");
                                                return ERROR;				// return ERROR.
                                        }
                              	}
                                else							// if more than 3 digits or no digits are there, print error.
                                {
                                   	printf("Error: IP Address has more then 3 digits\n");
                                        return ERROR;					// return ERROR.
                               	}
			}
		}
		else									// if character is not digit and dot, then print error message.
		{
			printf("Error: IP Address must only contain digit or dot\n");
			return ERROR;							// return ERROR.
		}
		i++;									// increment i value.
	}

	if(dots != 3)									// if 3 dots not present in ip address, print error message.
	{
		printf("Error: IP Address must contain exactly 3 dots\n");
		return ERROR;								// return ERROR.
	}

	return 0;									// return 0 if valid ip address.
}

// validate file present or not function definition.
int validate_file_present_or_not(char *file_name)					
{
	int fd = open(file_name, O_RDONLY);						// file opened in read only mode.

	if(fd == -1)
	{
		if(errno == ENOENT)							// if file not present in server directory.
		{
			printf("Error: %s file doesn't exist\n", file_name);
		}
		else if(errno == EACCES)						// if file is present and has no read permission
		{
			printf("Error: %s file doesn't have read permission\n", file_name);
		}
		return ERROR;								// return ERROR.
	}
	close(fd);									// close file descriptor.

	return 0;									// return 0 if no error.
}



