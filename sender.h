#pragma once
#ifndef SENDER_H
#define SENDER_H

#include <string>
#include <thread>
#include <atomic>
#include <iostream>
#include <stdexcept>
#include <WinSock2.h>

using namespace std;

extern atomic<bool> is_sending;

class Sender {
public:
	Sender(const string& ip, int port);
	~Sender();

	void send_packets();
private:
	string target_ip;
	int target_port;
	SOCKET sock;
	atomic<bool> is_connected;
	void connect_to_target();
	void cleanup();
};
#endif