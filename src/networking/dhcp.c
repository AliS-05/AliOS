/*
Sources: 

- RFC: https://www.rfc-editor.org/info/rfc2131/#section-3
- GFG: https://www.geeksforgeeks.org/computer-networks/dynamic-host-configuration-protocol-dhcp/
- Required Options: https://docs.cradlepoint.com/r/DHCP-Playbook/Required-Options


# Dynamic Host Configuration Protocol Notes:

- DHCP server listens on udp port 67, client listens on udp port 68
- DHCP consists of 4 phases: server discovery (client) , ip offer (server), ip request (client), acknowledgement (server)
- DORA: Discover, Offer, Request, Acknowledge

*/

#include <networking/udp.h>
#include <networking/dhcp.h>
#include <networking/networking.h> //for mac address
#include <core/utilities.h>
#include <core/memory.h>
#include <networking/arp.h>
#include <core/structures.h>

void handle_dhcp_ack(){
	print("DHCP ACK RECEIVED\n");
	send_arp_request(bridge_ip);
}

void send_dhcp_request(struct dhcp_packet* accepted_packet){

	accepted_packet->opcode = 1;
	accepted_packet->assigned_ip = 0;
	accepted_packet->client_ip = 0;
	accepted_packet->flags = btol16(0x8000);

	memset(&accepted_packet->options[0], 0, 64);
	
	accepted_packet->options[0] = 53; //message type
	accepted_packet->options[1] = 1; //length
	accepted_packet->options[2] = 3; //request

	accepted_packet->options[3] = 50; //requested ip address
	accepted_packet->options[4] = 4; //4 byte ip address
	uint32_t ip_copy = btol32(dhcp_assigned_ip);
	//5,6,7,8
	memcpy(&accepted_packet->options[5], (uint8_t*)&ip_copy, 4);

	accepted_packet->options[9] = 54; //dhcp server address (just default gateway)
	accepted_packet->options[10] = 4; //4 byte ip address
	//11,12,13,14
	memcpy(&accepted_packet->options[11], (uint8_t*)&bridge_ip, 4);
	accepted_packet->options[15] = 0xFF; //end

	send_udp(BROADCAST_IP, 68, 67, (uint8_t*)accepted_packet, sizeof(struct dhcp_packet));
	return;
}

void handle_dhcp_offer(struct dhcp_packet* offer_packet){
	dhcp_assigned_ip = btol32(offer_packet->assigned_ip);
	print("DEBUG: OFFERED IP ADDRESS\n");
	print_ip(dhcp_assigned_ip);
	send_dhcp_request(offer_packet);
	return;
}

void discover_dhcp_broadcast(){
		
	struct dhcp_packet d = {0};
	d.opcode = 1; //BOOTREQUEST
	d.hardware_type = 1; //ethernet
	d.hardware_length = 6;
	d.magic_cookie = btol32(0x63825363);

	memcpy(d.client_hardware_address, MAC_ADDRESS, 6);

	d.flags = ltob16(0x8000); //top bit specifies a broadcast reply.. ?

	d.options[0] = 53; //code 53 = DHCP message type
	d.options[1] = 1; //length
	d.options[2] = 1; //DHCP Discover

	d.options[3] = 0xFF; //255 = End

	send_udp(BROADCAST_IP, 68, 67, (uint8_t*)&d, sizeof(struct dhcp_packet));

	print("DEBUG: BROADCAST DCHP COMPLETE");
	return;
}

int check_dhcp_ack(struct dhcp_packet* p){
	uint8_t* opt = p->options;
	uint8_t* end = p->options + sizeof(p->options);

	while(opt < end){
		uint8_t code = opt[0];

		if(code == 255)        
			return true;
		if(code == 0){
			opt++;
			continue;
		}
		if(opt + 1 >= end)
			return false;

		uint8_t len = opt[1];
		if(code == 53 && len >= 1)
			return opt[2] == 5;  // code 53 value 5 = ACK

		opt += 2 + len;
	}
	return false;
}

void handle_dhcp(struct udp_header* udp_header){
	print("DEBUG: HANDLE DHCP RECEIVED\n");
	uint8_t* p = (uint8_t*)udp_header;
	p += sizeof(struct udp_header);
	
	uint8_t opcode = *p;
	
	if(((struct dhcp_packet*)p)->assigned_ip){
		if(check_dhcp_ack(((struct dhcp_packet*)p))){
			handle_dhcp_ack();
		} else {
			handle_dhcp_offer((struct dhcp_packet*)p);
		}
	} else {
		print("Received empty DHCP packet...\n");
	}
	return;
}

