#include <networking/arp.h>
#include <networking/networking.h>
#include <networking/ethernet.h>
#include <networking/udp.h>

struct ArpVector arpVector;

//void send_initial_arp_request(){
//	struct ethernet_header eth_h = {0};
//	struct arp_header arp_h = {0};
//
//	memset(&eth_h.macDestination, 0xFF, 6);
//	memcpy(&eth_h.macSouce, MAC_ADDRESS, 6);
//	eth_h.ethertype = ETHERTYPE_ARP;
//
//	arp_h.hardwareType = 1; //ethernet
//	arp_h.protocolType = 0x0800; //ipv4
//	arp_h.hardwareLen = 6;
//	arp_h.protocolLen = 4;
//	arp_h.operation = 1;
//	
//	arp_h.senderHardwareAddress
//	
//	if(dhcp_assigned_ip){
//		arp_h.senderIp = dhcp_assigned_ip;
//	} else {
//		arp_h.senderIp = this_host_ip;
//	}
//
//	arp_h.targetIp;
//
//}

void send_initial_arp_request(){
	uint8_t arp_initial_request[60] = {
		// destination mac (broadcast)
		0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
		// source mac (filled in below)
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		// ethertype: ARP
		0x08, 0x06,
		// ARP payload
		0x00, 0x01,             // Hardware Type: Ethernet
		0x08, 0x00,             // Protocl: IPv4
		0x06,                   // Hardware length
		0x04,                   // Protocol len
		0x00, 0x01,             // op code
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,   // Our mac address
		10, 0, 2, 15,           // SPA: 10.0.2.15 (our ip)
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // Target hardware Address: unknown, being asked for
		10, 0, 2, 1             // Target protocol address (Bridge Gateway / router)
	};

	for (int i = 0; i < 6; i++) {
		arp_initial_request[6 + i] = MAC_ADDRESS[i];   // source MAC
		arp_initial_request[22 + i] = MAC_ADDRESS[i];  // ARP sender MAC (SHA)
	}
	transmit_packet(arp_initial_request, 60);
}

void send_arp_request(uint32_t destIp){
	struct ethernet_header ethHead = {0};
	struct arp_header arpHead = {0};
	uint8_t packet[64] = {0};

	memset(ethHead.macDestination, 0xFF, 6);
	memcpy(ethHead.macSource, MAC_ADDRESS, 6);
	ethHead.ethertype = btol16(0x0806);

	arpHead.hardwareType = btol16(1);
        arpHead.protocolType = btol16(0x0800);
	arpHead.hardwareLen = 6;  
	arpHead.protocolLen = 4;
        arpHead.operation = btol16(1);
	memcpy(arpHead.senderHardwareAddress, MAC_ADDRESS, 6);


	if(dhcp_assigned_ip){
		arpHead.senderIp = btol32(dhcp_assigned_ip);
	} else {
		arpHead.senderIp = this_host_ip;    	
	}

	arpHead.targetIp = destIp;

	memcpy(packet, &ethHead, sizeof(struct ethernet_header));
	memcpy(packet + sizeof(struct ethernet_header), &arpHead, sizeof(struct arp_header));
	transmit_packet(packet , 60);
}


void arpVectorInit(struct ArpVector* vec){
	vec->size = 0;
	vec->capacity = 16;
	vec->data = malloc(sizeof(struct ArpEntry) * vec->capacity);
}

void arpVectorPush(struct ArpVector* arpvec, uint32_t ip, uint8_t* mac){
	struct ArpEntry newEntry;
	newEntry.ip = ip;
	memcpy(newEntry.mac, mac, 6);
	if(arpvec->size >= arpvec->capacity){
		arpvec->capacity *= 2;
		arpvec->data = realloc(arpvec->data, sizeof(struct ArpEntry) * arpvec->capacity);
	}
	arpvec->data[arpvec->size++] = newEntry;
}

uint8_t* arpVectorFind(struct ArpVector* arpvec, uint32_t ip){
	for(int i = 0; i < arpvec->size; i++){
		if(arpvec->data[i].ip == ip){
			return arpvec->data[i].mac;
		}
	}
	return NULL;
}	

void arpVectorFree(struct ArpVector* arpvec){
	free(arpvec->data);
}

void send_arp_reply(uint8_t* senderMac, uint32_t senderIp){
	struct ethernet_header ethHead = {0};
	struct arp_header arpHead = {0};
	uint8_t packet[64] = {0};
	
	memcpy(ethHead.macDestination, senderMac, 6);
	memcpy(ethHead.macSource, MAC_ADDRESS, 6);

	ethHead.ethertype = btol16(0x0806);

	arpHead.hardwareType = btol16(1);
        arpHead.protocolType = btol16(0x0800);
	arpHead.hardwareLen = 6;  
	arpHead.protocolLen = 4;
        arpHead.operation = btol16(2);

	memcpy(arpHead.senderHardwareAddress, MAC_ADDRESS, 6);
	memcpy(arpHead.targetHardwareAddress, senderMac, 6);

	if(dhcp_assigned_ip){
		arpHead.senderIp = btol32(dhcp_assigned_ip);
	} else {
		arpHead.senderIp = this_host_ip;    	
	}

	arpHead.targetIp = senderIp;

	memcpy(packet, &ethHead, sizeof(struct ethernet_header));
	memcpy(packet + sizeof(struct ethernet_header), &arpHead, sizeof(struct arp_header));
	transmit_packet(packet , 60);
}

//void send_arp_reply(uint8_t* senderMac, uint32_t senderIp){
//	uint8_t arp_reply[60] = {
//		// destination mac (broadcast)
//		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
//		// source mac (filled in below)
//		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
//		// ethertype: ARP
//		0x08, 0x06,
//		// ARP payload
//		0x00, 0x01,             // Hardware Type: Ethernet
//		0x08, 0x00,             // Protocl: IPv4
//		0x06,                   // Hardware length
//		0x04,                   // Protocol len
//		0x00, 0x02,             // op code
//		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,   // Sender Hardware Address (SHA)
//		10, 0, 2, 15,           // SPA: 10.0.2.15 
//		0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  // Target hardware Address: unknown, being asked for
//		10, 0, 2, 1            // Target protocol address: 10.0.2.2 (SLIRP gateway)
//	};
//
//	for (int i = 0; i < 6; i++) {
//		arp_reply[0 + i] = senderMac[i];     //destination mac address
//		arp_reply[6 + i] = MAC_ADDRESS[i];   // source MAC (our mac)
//		arp_reply[22 + i] = MAC_ADDRESS[i];  // sender hardware address (ours)
//		arp_reply[32 + i] = senderMac[i];
//		//
//	}
//	memcpy(&arp_reply[38], &senderIp, sizeof(uint32_t));
//	transmit_packet(arp_reply, 60);
//
//}



void handle_arp(uint8_t* packetBuffer){
	uint8_t* arp = packetBuffer + 14; // skip the 14-byte Ethernet header

	uint16_t opCode = (arp[6] << 8) | arp[7];
	if(opCode == 1){ //arp reply (someone asked for our ip)
		//arp request
		//try to fill in sender information
		uint8_t senderMac[6];
		memcpy(senderMac, arp + 8, 6); // SHA field

		uint32_t senderIp;
		memcpy(&senderIp, arp + 14, 4); // SPA field

		if(arpVectorFind(&arpVector, senderIp) == NULL){
			arpVectorPush(&arpVector, senderIp, senderMac);
		}
		//send reply packet
		uint32_t targetIp;
		memcpy(&targetIp, arp + 24, 4); // TPA field
		if(btol32(targetIp) != dhcp_assigned_ip && btol32(targetIp) != this_host_ip)
			return;
		send_arp_reply(senderMac, senderIp);
	}
	if (opCode == 2){ //arp discovery (were asking for someones ip)
		//reply from the switch, i think, telling us the mac address of an ip
		//arp reply
		uint8_t senderMac[6];
		memcpy(senderMac, arp + 8, 6); // SHA field

		uint32_t senderIp;
		memcpy(&senderIp, arp + 14, 4); // SPA field

		if(arpVectorFind(&arpVector, senderIp) == NULL){
			arpVectorPush(&arpVector, senderIp, senderMac);
		}
	}
}


//compares subnet masks and returns gateway ip if you need routing else just returns the destIp
uint32_t next_hop(uint32_t destIp){
	if(destIp == 0xFFFFFFFF){
		return destIp;
	}
	if(dhcp_assigned_ip){
		if((destIp & subnet_mask) == (btol32(dhcp_assigned_ip) & subnet_mask)){
			return destIp;
		} else {
			return bridge_ip;
		}
	}
	else {
		if((destIp & subnet_mask) == (this_host_ip & subnet_mask)){
			return destIp;
		} else {
			return bridge_ip;
		}
	}
}
