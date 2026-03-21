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







/* Common file for server & client*/

#ifndef TFTP_H
#define TFTP_H

#include <stdint.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>


// macro's

#define PORT 6969
#define BUFFER_SIZE 516  // TFTP data packet size (512 bytes data + 4 bytes header)
#define TIMEOUT_SEC 5    // Timeout in seconds


// TFTP OpCodes
typedef enum {
    RRQ = 1,  // Read Request
    WRQ = 2,  // Write Request
    DATA = 3, // Data Packet
    ACK = 4,  // Acknowledgment
    ERROR = 5 // Error Packet
} tftp_opcode;


// TFTP Packet Structure
typedef struct {
    uint16_t opcode; // Operation code (RRQ/WRQ/DATA/ACK/ERROR)
    union {
        struct {
            char filename[256];
            char mode[8];  // Typically "octet"
        } request;  // RRQ and WRQ
        struct {
            uint16_t block_number;
            char data[512];
        } data_packet; // DATA
        struct {
            uint16_t block_number;
        } ack_packet; // ACK
        struct {
            uint16_t error_code;
            char error_msg[512];
        } error_packet; // ERROR
    } body;
} tftp_packet;


// function prototype of function definition present in tftp.c file in server.

void send_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet);
void receive_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet);


#endif // TFTP_H
