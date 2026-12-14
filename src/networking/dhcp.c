/*
Sources: 

- RFC: https://www.rfc-editor.org/info/rfc2131/#section-3
- GFG: https://www.geeksforgeeks.org/computer-networks/dynamic-host-configuration-protocol-dhcp/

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

void handle_dhcp_ack(){
	
}

void send_dhcp_request(struct dhcp_packet* accepted_packet){
	accepted_packet->opcode = 1;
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

	send_udp(BROADCAST_IP, 68, 67, (uint8_t*)&d, sizeof(struct dhcp_packet));
	print("DEBUG: BROADCAST DCHP COMPLETE");
	return;
}

void handle_dhcp(struct udp_header* udp_header){
	print("DEBUG: HANDLE DHCP RECEIVED\n");
	uint8_t* p = (uint8_t*)udp_header;
	p += sizeof(struct udp_header);
	
	uint8_t opcode = *p;
	
	if(((struct dhcp_packet*)p)->assigned_ip){
		handle_dhcp_offer((struct dhcp_packet*)p);
	} else {
		print("Received empty DHCP packet...");
		print("\n");
	}
	return;
}

