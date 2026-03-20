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
 *                                      1. connect:
 *                                              -> If already connected to server, then prints error
 *                                              -> And if not connected, asks user for ip address to connect.
 *                                              -> Then validates ip address.
 *                                              -> Validation:
 *                                                      => ip address must only contain digits and dots.
 *                                                      => ip address must not start or end with dot.
 *                                                      => ip address must not contain more than one dot between digits.
 *                                                      => ip address more than one digts, must not contain zero at start(ex: 127.0.0.01 -> here 01)
 *                                                      => ip address must range between "0.0.0.0" to "255.255.255.255".
 *                                                      => ip address must contain exactly 3 dots.
 *                                              -> If all validation is true then connect request is sent to server.
 *                                              -> If server responds to request send, then connected to server message is printed.
 *                                              -> Else if even after 3 seconds server doesn't respond, then error message is printed and back to menu.
 *
 *                                      2. disconnect:
 *                                              -> If not connected to server, then error message is printed.
 *                                              -> If connected to server, then the client is disconnected from server and back to menu.
 *
 *                                      3. get:
 *                                              -> If not connected to server, then prints error.
 *                                              -> If connected to server, then asks user to enter file name to download from server.
 *                                              -> Read Request (RRQ), mode and file name is sent to server.
 *                                              -> Validation of file:
 *                                                              => file present or not in server directory.
 *                                                              => And if file present, then file read permission should be there.
 *                                              -> If any one validation is false, then ERROR - opcode and error message is send to client.
 *                                              -> And in client that error message is printed and back to menu.
 *                                              -> If valid, then "receive file operation" is done in client, file is opened in write mode.
 *                                              -> If file is not present in client directory, then file is created.
 *                                              -> If file is present with no write permission, then file permission changed to "0644"-default permission.
 *                                              -> If file is present with some content in it, then the file contents are cleared.
 *                                              -> Mode is checked, if mode is "octet" then 1 byte each is received from server then written to file.
 *                                              -> Then acknowledgement(ACK) is sent to server after each 1 byte data is received till no bytes is received.
 *                                              -> If mode is "normal" or "netascii", then 512 bytes are received from server till data is less then 512.
 *                                              -> For each 512 or less bytes of data, acknowledgement(ACK) is sent to server.
 *                                              -> Then if file download is success, then success message is printed else error message is printed.
 *                                              -> In server "send file operation" is done, file opened in read mode.
 *                                              -> If "octet" mode, then 1 byte each is read from file and sent to client.
 *                                              -> Then ACK is received from client, till no bytes is read from file.
 *                                              -> If "normal" mode, then similar as octet is done only change is bytes, in normal bytes is 512.
 *                                              -> If "neatscii" mode, then '\r' is added before '\n' in each read 512 bytes and sent to client.
 *                                              -> Then ACK is received from client, till less than 512 bytes are read.
 *                                              -> If success, then success message is printed else error message is printed and back to menu.
 *
 *                                      4. put:
 *                                              -> If not connected to server, then error message is printed.
 *                                              -> If connected too server, then asks user to enter file name to upload to server.
 *                                              -> Then entered file is validated:
 *                                                              => file present or not in client directory.
 *                                                              => And if file present, then file read permission should be there.
 *                                              -> If any one validation is false, then error message is printed and back to menu.
 *                                              -> Write Request (WRQ), mode and file name is sent to server.
 *                                              -> And then acknowledge(ACK) is received from server to client.
 *                                              -> Then in client "send file opertion" is done, file opened in read mode.
 *                                              -> If "octet" mode, then 1 byte each is read from file and sent to server.
 *                                              -> Then ACK is received from server, till no bytes is read from file.
 *                                              -> If "normal" mode, then similar as octet is done only change is bytes, in normal bytes is 512.
 *                                              -> If "neatscii" mode, then '\r' is added before '\n' in each read 512 bytes and sent to server.
 *                                              -> Then ACK is received from server, till less than 512 bytes are read.
 *                                              -> If success, then success message is printed else error message is printed and back to menu.
 *                                              -> In server "receive file operation" is done, file opened in write mode.
 *                                              -> If file is not present in server directory, then file is created.
 *                                              -> If file is present with no write permission, then file permission changed to "0644"-default permission.
 *                                              -> If file is present with some content in it, then the file contents are cleared.
 *                                              -> Mode is checked, if mode is "octet" then 1 byte each is received from client then written to file.
 *                                              -> Then acknowledgement(ACK) is sent to client after each 1 byte data is received till no bytes is received.
 *                                              -> If mode is "normal" or "netascii", then 512 bytes are received from client till data is less then 512.
 *                                              -> For each 512 or less bytes of data, acknowledgement(ACK) is sent to client.
 *                                              -> Then if file download is success, then success message is printed else error message is printed.
 *
 *                                      5. mode:
 *                                              -> "normal" / "octet" / "netascii", from these any one mode can be choosen.
 *                                              -> Asks user for mode to enter.
 *                                              -> Validates entered mode, entered mode should one of 3 from above mentioned.
 *                                              -> If valid, mode is changed, else error message is printed and back to menu.
 *
 *                                      6. exit:
 *                                              -> If connected to server, then first client is disconnected from server and then terminates(exits).
 *                                              -> If not connected to server, then directly terminates the program(exits).
 *
 */






/* Common file for server & client*/

#ifndef TFTP_H
#define TFTP_H

#include <stdint.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>


// macro's

#define PORT 6969
#define BUFFER_SIZE 516  // TFTP data packet size (512 bytes data + 4 bytes header)
#define TIMEOUT_SEC 3    // Timeout in seconds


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


extern int req_block_no;


// function prototype of function definition present in tftp.c file in client.

void send_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet);
void receive_file(int sockfd, struct sockaddr_in client_addr, socklen_t client_len, tftp_packet *packet);


#endif // TFTP_H
