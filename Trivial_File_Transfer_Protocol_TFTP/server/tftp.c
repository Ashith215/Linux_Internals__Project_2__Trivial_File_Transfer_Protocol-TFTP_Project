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







/* Common file for server & client */

#include "tftp.h"


// send file to client function definition.

void send_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet) 
{
    // Implement file sending logic here

	char filename[256];
	strcpy(filename, packet->body.request.filename);		// file name in packet structure copied to filename.


	int fd = open(filename, O_RDONLY);				// file opened in read only mode.

        int bytes;
        int netascii = 0;
        if(strcmp(packet->body.request.mode, "normal") == 0)		// if mode is normal.
        {
                bytes = 512;
        }
        else if(strcmp(packet->body.request.mode, "octet") == 0)	// if mode is octet.
        {
                bytes = 1;
        }
        else								// if mode is netascii.
        {
                netascii = 1;
                bytes = 0;
        }


        int ret = 0;
        int data_block_no = 0;
        int newline_flag = 0;
        do
        {
                if(netascii == 1)					// if mode => netascii.
                {
                        char buf[512];
                        int i = 0;
                        char ch;

                        while(read(fd, &ch, 1) == 1 && i < 512)		// 1 character each is read till total of 512 bytes are read.
                        {
                                if(ch == '\n' && i == 511)		// if last bytes is '\n', then '\r' is stored and '\n' is read in next 512 bytes.
                                {
                                        buf[i++] = '\r';
                                        off_t new_pos = lseek(fd, -1, SEEK_CUR);	// fd pointer is moved to '\n' again.
                                        newline_flag = 1;
                                        break;
                                }
                                else if(ch == '\n' && newline_flag == 1)		// if '\n' and previously '\r' is added, then only '\n' is added.
                                {
                                        newline_flag = 0;
                                }
                                else if(ch == '\n' && newline_flag == 0)		// if '\n' and previously '\r' not added, then '\r' is added.
                                {
                                        buf[i++] = '\r';
                                }

                                buf[i++] = ch;						// read character is added to buffer.
                        }
                        memcpy(packet->body.data_packet.data, buf, i);			// buffer memmory is copied to packet buffer.
                        if(i == 512)							// if 512 bytes read, then bytes updated to 512.
                        {
                                bytes = 512;
                        }
                        ret = i;							// ret is updated with i value.
                }
                else
                {
                        ret = read(fd, packet->body.data_packet.data, bytes);		// bytes number of character is read from file & stored to packet.
                }

                data_block_no++;
                packet->body.data_packet.block_number = htons(data_block_no);		// block number in packet->data_packet structure is updated.
                packet->opcode = htons(DATA);						// opcode in packet updated.

		// send DATA => opcode to server
                sendto(sockfd, packet, ret + 4, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));

		// received updated opcode from server.
                int n = recvfrom(sockfd, packet, BUFFER_SIZE, 0, (struct sockaddr *)&client_addr, &client_len);

		// if not received packet after 3 seconds or received opcode other than ACK.
                if(n < 0 || ntohs(packet->opcode) != ACK)
                {
                        break;
                }


        }while(ret == bytes);

        if(ntohs(packet->opcode) == ACK)	// if opcode is ACK.
        {
                printf("Successfully sent %s file to client\n", filename);
        }
        else					// if opcode is not ACK.
        {
                printf("Error: Failed to send %s file to client\n", filename);
        }

        close(fd);				// close file pointer.


    // Implement file sending logic here
    // open file in rd mode.
    /*
        * read 512 bytes of data from file.
        * send the buffer to client.
        * recv the ack.
        * based on ack, send next pack or same pack.
    */
}


// receive file from client function definition.

void receive_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet) 
{
    // Implement file receiving logic here

	char filename[256];
	strcpy(filename, packet->body.request.filename);			// file name in packet structure copied to filename.

	int fd = open(filename, O_WRONLY | O_CREAT | O_EXCL, 0644);		// open file in write mode, create if file not present.

        if(fd == -1)
        {
                if(errno == EEXIST)						// if file already present.
                {
                        fd = open(filename, O_WRONLY);				// open file in write only mode.
			if(fd == -1)
			{
				if(errno == EACCES)				// if file has on write permission.
				{
					if(chmod(filename, 0644) == -1)		// change file permission to default permision(i.e, - "0644").
					{
						perror("chmod failed");		// if chmod failed.
                        			return;
					}
				}
			}
			else
			{
				close(fd);					// close file descriptor if opened with write permission.
			}
                        fd = open(filename, O_WRONLY | O_TRUNC);		// open file in write only mode and clear contents inside the file.
                }
        }
        
	int ret;
	// if mode is normal or netascii.
        if(strcmp(packet->body.request.mode, "normal") == 0 || strcmp(packet->body.request.mode, "netascii") == 0)
        {
          	ret = 512;
        }
        else	// if mode is octet.
        {
           	ret = 1;
        }

        uint16_t block_no;
        int bytes;
        do
        {
		// receive data packet from client.
                int n = recvfrom(sockfd, packet, BUFFER_SIZE, 0, (struct sockaddr *)&client_addr, &client_len);
                
		// if not received after 3 seconds or not received DATA opcode from client.
		if(n < 0 || ntohs(packet->opcode) != DATA)
                {
                        printf("Error: Failed to receive %s file from client\n", filename);
                        return;
                }
                block_no = ntohs(packet->body.data_packet.block_number);		// block_no is updated.
                bytes = n - 4;								// bytes is updated.

                write(fd, packet->body.data_packet.data, bytes);			// writes bytes number of character to file.

                packet->opcode = htons(ACK);						// opcode updated to ACK.
                packet->body.ack_packet.block_number = htons(block_no);

		// send ACK to client.
                sendto(sockfd, packet, sizeof(*packet), 0, (struct sockaddr *)&client_addr, sizeof(client_addr));

        }while(ret == bytes);

        if(ntohs(packet->opcode) == ACK)	// if opcode is ACK.
        {
                printf("Successfully received %s file from client\n", filename);
        }
        else					// if opcode is not ACK.
        {
                printf("Error: Failed to receive %s file from client\n", filename);
        }

        close(fd);				// close file descriptor.


    // Implement file receiving logic here
    // open file in wr mode.

    /*
        * recv the buffer from client.
        * write the buffer to file.
        * send the ack.
    */
}


