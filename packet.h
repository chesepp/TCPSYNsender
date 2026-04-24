#pragma once
#ifndef PACKET_H
#define PACKET_H

#include <iostream>
#include <cstring>
using namespace std;
#define MAX_PAYLOAD_SIZE 1024

enum PacketType {
	DATA = 1,
	ACK,
	CONTROL,
	SYN
};
struct Packet {
	PacketType type;
	uint32_t payload_size;
	char payload[MAX_PAYLOAD_SIZE];
	Packet(PacketType t = DATA, const char* data = "", uint32_t size = 0) {
		type = t;
		payload_size = size;
		memset(payload, 0, MAX_PAYLOAD_SIZE);
		if (size > 0) {
			memcpy(payload, data, size);
		}
	}
	static Packet create_syn_packet() {
		Packet syn_packet(SYN, nullptr, 0);
		return syn_packet;
	}
	void print() const {
		cout << "Packet Type: " << type << endl;
		cout << "Payload Size: " << payload_size << endl;
		cout << "Payload: " << payload << endl;
		if (payload_size > 0)
		{
			cout.write(payload, payload_size);
		}
		cout << endl;
	}
	
	size_t serialize(char* buffer) const {
		size_t offset = 0;
		memcpy(buffer + offset, &type, sizeof(type));
		offset += sizeof(type);
		memcpy(buffer + offset, &payload_size, sizeof(payload_size));
		offset += sizeof(payload_size);
		memcpy(buffer + offset, payload, payload_size);
		return offset + payload_size;
	}
	static Packet deserialize(const char* buffer) {
		Packet packet;
		size_t offset = 0;
		memcpy(&packet.type, buffer + offset, sizeof(packet.type));
		offset += sizeof(packet.type);
		memcpy(&packet.payload_size, buffer + offset, sizeof(packet.payload_size));
		offset += sizeof(packet.payload_size);
		memcpy(packet.payload, buffer + offset, packet.payload_size);
		return packet;
	}
private:
	string type_to_string() const {
		switch (type) {
		case DATA: return "DATA";
		case ACK: return "ACK";
		case CONTROL: return "CONTROL";
		case SYN: return "SYN";
		default: return "UNKNOWN";
		}
	}
};
#endif // PACKET_H