<span style="color: blue">ctrl + shift + v to preview markdown in vscode (this is here for me)</span>   


# there is a few layers.

* physical
* ethernet
* ip
* tcp
* data

physical is electrical wires. we dont bother with that. ethernet makes sure its the correct machine. ip makes sure its the correct network (and how to take it there). tcp makes sure its the correct app/service (eg chrome or league of legends or another chrome tab) that contacts the correct app/service on the other machine. and data is data.

---

# the important parts

before we dive to ALL the details, i wanna outline what i think the main function of each layer is

* ethernet basically needs a source mac adress and a destination mac adress (mac adress = the way to identify machines).
* ip wants a source and destination ip adress
* tcp is where it gets interesting. it needs a source and destination port (how original), but also because here fragmentation (or as chat gpt wants me to call it **segmentation** (i just like tho word better)) happens a lot more often, u need a few more things

  * like sequence numbers
  * and flags
    the rest is kinda mehh (small fries)

---

# sequence numbers and ACK

sequence numbers are again in source and destination and they are initially this happens.

* i generate a random number and put it as my source sequence number (for destination for now is 0)
* then i fip the flag that i want to start comunication (SYN flag), and send it to where it needs to go
* the other guy sends back a packet where he has is source flag as a random number he generated (and now i know it), and also raises my sequence number by 1. like saying, im ready to receive. he also flips the aknolegment flag, and because its the start of a new conversation the SYN flag
* now i also gotta send an aknolegment flag, but i can imediatly also send my data packets (so for this is to establish comunication. no data was exchanged)
* the data pakage (or pakages) are send and mark my random number + how mych data is being sent (eg source sequence number = 12345 and data lenght = 4)
* why do we do this... cuz the other guy always sends aknolegment of what he receives. which means if a pakage is lost, i dont see an acknolegment (ACK), so i know to send it again after some time. also he can arange them correctly. (eg if i send

  ```text
  source sequence number = 12345 and data lenght = 4
  source sequence number = 12349 and data lenght = 5
  source sequence number = 12355 and data lenght = 6
  ```

  and he receives

  ```text
  source sequence number = 12349 and data lenght = 5
  source sequence number = 12355 and data lenght = 6
  source sequence number = 12345 and data lenght = 4
  ```

  he knows how to put them together. it makes sense)

basically on the tcp layer we play with sequenses and flags

---

# now for a more full discription each layer actually has these things

## ethernet

* destination_mac[6]
* source_mac[6]
* ether_type (do u use ipv4. ipv6. something else. etc)

---

## ip

* version_ihl

* total_length
  (these 2 basically say Header Length. in my opinion a silly way of doing it. it could just be a hardcoded number of bytes)

* dscp_ecn (used for trafic priority n stuff)

* identification

* flags_fragment_offset
  (these have to do with fragmentation on the ip lvl (example down bellow ))

* ttl (hop count to avoid infinite loops)

* protocol (what do we use. tcp. udp. something else etc)

* checksum (self explanitory)

* source_ip (the main charachters)

* destination_ip

---

## tcp

* source_port (the main charachters)

* destination_port

* sequence_number

* acknowledgement_number

* data_offset

* flags

* window_size (basically always 65432 or whatever. how much total data i can fit... example down bellow)

* checksum (self explanitory)

* urgent_pointer (old. aways 0)

---

# what i havent covered.

ipv6. udp. siilar concepts, but stuff goes in other places and at the end of the day, just use this... ok

> i can fit this much ooooooo
> u start sending data. i receive. o. then another o. then another o. u send me this many o's
> ooooooooooooooooooooooo
> i cant fit that. i will lose data. and thats why window_size exists

> also fun fact. only in tcp we send pakage again. if a pakages is corupted and we detect that at the ethernet or ip layer, we dont ask for it again (we dont send the ACK)

> Imagine TCP created an IP packet that is too large for the next network link. (ex IP packet = 4000 bytes. Next network:maximum = 1500 bytes). this is where u would use fragmentation. its basically its to get from one node to the other if a node is small. and tcp segmentation is to make sure the receiver gets all the data


# very usefull example

```cpp
// dont be discouraged by the code. the only thing we are doing is making one big variable
// but because its inconvinient to edit spesific places on the variable (so it matches with)
// the interent way of "where things should go. otherwise i wont find them", we make it easy
// to edit spesific places directly. thats what all the structs are for. ease of use
// the final product is packet. stuck a lot of those and u have communication

#include <cstdint>
#include <iostream>
#include <vector>
#include <iomanip>

// use SYN | ACK to flip both flags
constexpr uint8_t FIN = 0x01;
constexpr uint8_t SYN = 0x02;
constexpr uint8_t RST = 0x04;
constexpr uint8_t PSH = 0x08;
constexpr uint8_t ACK = 0x10;
constexpr uint8_t URG = 0x20;


struct EthernetHeader
{
    uint8_t destination_mac[6];
    uint8_t source_mac[6];
    uint16_t ether_type;
    
};


struct IPv4Header
{
    uint8_t version_ihl;
    uint8_t dscp_ecn;
    uint16_t total_length;
    uint16_t identification;
    uint16_t flags_fragment_offset;
    uint8_t ttl;
    uint8_t protocol;
    uint16_t checksum;
    uint32_t source_ip;
    uint32_t destination_ip;
    
};


struct TCPHeader
{
    uint16_t source_port;
    uint16_t destination_port;

    uint32_t sequence_number;
    uint32_t acknowledgement_number;

    uint8_t data_offset;
    uint8_t flags;

    uint16_t window_size;

    uint16_t checksum;
    uint16_t urgent_pointer;
};


int main()
{
    /*
        CLIENT -> SERVER
        1. SYN
    */

    TCPHeader client_syn{};

    client_syn.source_port = 50000;
    client_syn.destination_port = 80;

    client_syn.sequence_number = 2847361921;
    client_syn.acknowledgement_number = 0;

    client_syn.data_offset = 5;
    client_syn.flags = SYN;

    client_syn.window_size = 65535;
    client_syn.checksum = 0;
    client_syn.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "SYN\n\n";


    /*
        SERVER -> CLIENT
        2. SYN + ACK

        ACK = client's SYN + 1
    */

    TCPHeader server_syn_ack{};

    server_syn_ack.source_port = 80;
    server_syn_ack.destination_port = 50000;

    server_syn_ack.sequence_number = 391827461;
    server_syn_ack.acknowledgement_number = 2847361922; // +1

    server_syn_ack.data_offset = 5;
    server_syn_ack.flags = SYN | ACK;

    server_syn_ack.window_size = 65535;
    server_syn_ack.checksum = 0;
    server_syn_ack.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "SYN + ACK\n\n";


    /*
        CLIENT -> SERVER
        3. ACK

        ACK = server's SYN + 1

        At this point the three-way handshake is complete.
    */

    TCPHeader client_ack{};

    client_ack.source_port = 50000;
    client_ack.destination_port = 80;

    client_ack.sequence_number = 2847361922;
    client_ack.acknowledgement_number = 391827462; // +1

    client_ack.data_offset = 5;
    client_ack.flags = ACK;

    client_ack.window_size = 65535;
    client_ack.checksum = 0;
    client_ack.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "ACK\n\n";


    /*
        CLIENT -> SERVER
        DATA 1

        "HELLO "

        6 bytes:
            2847361922 - 2847361927

        Therefore the next expected byte is:

            2847361928
    */

    TCPHeader client_data1{};

    client_data1.source_port = 50000;
    client_data1.destination_port = 80;

    client_data1.sequence_number = 2847361922;
    client_data1.acknowledgement_number = 391827462;

    client_data1.data_offset = 5;
    client_data1.flags = ACK;

    client_data1.window_size = 65535;
    client_data1.checksum = 0;
    client_data1.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "ACK + DATA: \"HELLO \"\n\n";


    /*
        SERVER -> CLIENT
        ACK

        Server received 6 bytes.

        ACK = 2847361928
    */

    TCPHeader server_ack1{};

    server_ack1.source_port = 80;
    server_ack1.destination_port = 50000;

    server_ack1.sequence_number = 391827462;
    server_ack1.acknowledgement_number = 2847361928; // +5 +1

    server_ack1.data_offset = 5;
    server_ack1.flags = ACK;

    server_ack1.window_size = 65535;
    server_ack1.checksum = 0;
    server_ack1.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "ACK: 2847361928\n\n";


    /*
        CLIENT -> SERVER
        DATA 2

        "WORLD "

        6 bytes:
            2847361928 - 2847361933

        Next expected:

            2847361934
    */

    TCPHeader client_data2{};

    client_data2.source_port = 50000;
    client_data2.destination_port = 80;

    client_data2.sequence_number = 2847361928; // +5 +1
    client_data2.acknowledgement_number = 391827462;

    client_data2.data_offset = 5;
    client_data2.flags = ACK;

    client_data2.window_size = 65535;
    client_data2.checksum = 0;
    client_data2.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "ACK + DATA: \"WORLD \"\n\n";


    /*
        SERVER -> CLIENT
        ACK
    */

    TCPHeader server_ack2{};

    server_ack2.source_port = 80;
    server_ack2.destination_port = 50000;

    server_ack2.sequence_number = 391827462;
    server_ack2.acknowledgement_number = 2847361934;

    server_ack2.data_offset = 5;
    server_ack2.flags = ACK;

    server_ack2.window_size = 65535;
    server_ack2.checksum = 0;
    server_ack2.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "ACK: 2847361934\n\n";


    /*
        CLIENT -> SERVER
        DATA 3

        "THIS "

        5 bytes:
            2847361934 - 2847361938

        This packet will arrive successfully.
    */

    TCPHeader client_data3{};

    client_data3.source_port = 50000;
    client_data3.destination_port = 80;

    client_data3.sequence_number = 2847361934;
    client_data3.acknowledgement_number = 391827462;

    client_data3.data_offset = 5;
    client_data3.flags = ACK;

    client_data3.window_size = 65535;
    client_data3.checksum = 0;
    client_data3.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "ACK + DATA: \"THIS \"\n\n";


    /*
        SERVER -> CLIENT
        ACK
    */

    TCPHeader server_ack3{};

    server_ack3.source_port = 80;
    server_ack3.destination_port = 50000;

    server_ack3.sequence_number = 391827462;
    server_ack3.acknowledgement_number = 2847361939;

    server_ack3.data_offset = 5;
    server_ack3.flags = ACK;

    server_ack3.window_size = 65535;
    server_ack3.checksum = 0;
    server_ack3.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "ACK: 2847361939\n\n";


    /*
        CLIENT -> SERVER
        DATA 4

        "TEST "

        5 bytes:
            2847361939 - 2847361943

        INTENTIONALLY LOST!

        The server never sees this packet.
    */

    TCPHeader client_data4{};

    client_data4.source_port = 50000;
    client_data4.destination_port = 80;

    client_data4.sequence_number = 2847361939;
    client_data4.acknowledgement_number = 391827462;

    client_data4.data_offset = 5;
    client_data4.flags = ACK;

    client_data4.window_size = 65535;
    client_data4.checksum = 0;
    client_data4.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "ACK + DATA: \"TEST \" [LOST]\n\n";


    /*
        CLIENT -> SERVER
        DATA 5

        "123"

        This arrives even though DATA 4 was lost.

        Sequence starts at:

            2847361944

        But the server is still waiting for:

            2847361939
    */

    TCPHeader client_data5{};

    client_data5.source_port = 50000;
    client_data5.destination_port = 80;

    client_data5.sequence_number = 2847361944;
    client_data5.acknowledgement_number = 391827462;

    client_data5.data_offset = 5;
    client_data5.flags = ACK;

    client_data5.window_size = 65535;
    client_data5.checksum = 0;
    client_data5.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "ACK + DATA: \"123\" [OUT OF ORDER]\n\n";


    /*
        SERVER -> CLIENT
        DUPLICATE ACK

        The server received bytes beginning at 2847361944,
        but it is still missing 2847361939.

        So it keeps acknowledging:

            2847361939

        This effectively tells the client:

            "I still need byte 2847361939."
    */

    TCPHeader server_duplicate_ack{};

    server_duplicate_ack.source_port = 80;
    server_duplicate_ack.destination_port = 50000;

    server_duplicate_ack.sequence_number = 391827462;
    server_duplicate_ack.acknowledgement_number = 2847361939;

    server_duplicate_ack.data_offset = 5;
    server_duplicate_ack.flags = ACK;

    server_duplicate_ack.window_size = 65535;
    server_duplicate_ack.checksum = 0;
    server_duplicate_ack.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "DUPLICATE ACK: 2847361939\n";
    std::cout << "Missing data detected\n\n";


    /*
        CLIENT -> SERVER
        RETRANSMISSION

        Client sends DATA 4 again.

        Same sequence number.
        Same data.

        TCP does NOT give the retransmitted data a new
        sequence number.

        It is the same bytes being sent again.
    */

    TCPHeader client_retransmission{};

    client_retransmission.source_port = 50000;
    client_retransmission.destination_port = 80;

    client_retransmission.sequence_number = 2847361939;
    client_retransmission.acknowledgement_number = 391827462;

    client_retransmission.data_offset = 5;
    client_retransmission.flags = ACK;

    client_retransmission.window_size = 65535;
    client_retransmission.checksum = 0;
    client_retransmission.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "RETRANSMISSION: \"TEST \"\n\n";


    /*
        SERVER -> CLIENT
        ACK

        Now the missing bytes have arrived.

        The server can combine:

            "HELLO "
            "WORLD "
            "THIS "
            "TEST "
            "123"

        into the correct ordered stream.
    */

    TCPHeader server_ack4{};

    server_ack4.source_port = 80;
    server_ack4.destination_port = 50000;

    server_ack4.sequence_number = 391827462;
    server_ack4.acknowledgement_number = 2847361947;

    server_ack4.data_offset = 5;
    server_ack4.flags = ACK;

    server_ack4.window_size = 65535;
    server_ack4.checksum = 0;
    server_ack4.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "ACK: 2847361947\n\n";


    /*
        ========================================================
        CLIENT FINISHES
        ========================================================

        Client has finished sending.

        FIN consumes one sequence number.

        Current client sequence number:

            2847361947

        Therefore the server will acknowledge:

            2847361948
    */

    TCPHeader client_fin{};

    client_fin.source_port = 50000;
    client_fin.destination_port = 80;

    client_fin.sequence_number = 2847361947;
    client_fin.acknowledgement_number = 391827462;

    client_fin.data_offset = 5;
    client_fin.flags = FIN | ACK;

    client_fin.window_size = 65535;
    client_fin.checksum = 0;
    client_fin.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "FIN + ACK\n\n";


    /*
        SERVER -> CLIENT
        ACK

        The server acknowledges the FIN.

        ACK = 2847361948

        The server can STILL send data after this.

        The client has stopped sending, but the server's
        direction is still open.
    */

    TCPHeader server_fin_ack{};

    server_fin_ack.source_port = 80;
    server_fin_ack.destination_port = 50000;

    server_fin_ack.sequence_number = 391827462;
    server_fin_ack.acknowledgement_number = 2847361948;

    server_fin_ack.data_offset = 5;
    server_fin_ack.flags = ACK;

    server_fin_ack.window_size = 65535;
    server_fin_ack.checksum = 0;
    server_fin_ack.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "ACK: 2847361948\n\n";


    /*
        SERVER -> CLIENT
        DATA

        The server is now the sender.

        Its own sequence number is still:

            391827462

        because it hasn't sent any data yet.

        Suppose it sends:

            "BYE"

        3 bytes.
    */

    TCPHeader server_data{};

    server_data.source_port = 80;
    server_data.destination_port = 50000;

    server_data.sequence_number = 391827462;
    server_data.acknowledgement_number = 2847361948;

    server_data.data_offset = 5;
    server_data.flags = ACK;

    server_data.window_size = 65535;
    server_data.checksum = 0;
    server_data.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "ACK + DATA: \"BYE\"\n\n";


    /*
        CLIENT -> SERVER
        ACK

        Server sent 3 bytes:

            391827462
            391827463
            391827464

        So the client expects:

            391827465
    */

    TCPHeader client_final_ack{};

    client_final_ack.source_port = 50000;
    client_final_ack.destination_port = 80;

    client_final_ack.sequence_number = 2847361948;
    client_final_ack.acknowledgement_number = 391827465;

    client_final_ack.data_offset = 5;
    client_final_ack.flags = ACK;

    client_final_ack.window_size = 65535;
    client_final_ack.checksum = 0;
    client_final_ack.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "ACK: 391827465\n\n";


    /*
        SERVER -> CLIENT
        FIN + ACK

        Server has now finished sending too.

        Its FIN uses:

            SEQ = 391827465

        So the client will acknowledge:

            391827466
    */

    TCPHeader server_fin{};

    server_fin.source_port = 80;
    server_fin.destination_port = 50000;

    server_fin.sequence_number = 391827465;
    server_fin.acknowledgement_number = 2847361948;

    server_fin.data_offset = 5;
    server_fin.flags = FIN | ACK;

    server_fin.window_size = 65535;
    server_fin.checksum = 0;
    server_fin.urgent_pointer = 0;

    std::cout << "SERVER -> CLIENT\n";
    std::cout << "FIN + ACK\n\n";


    /*
        CLIENT -> SERVER
        FINAL ACK

        The server's FIN consumed one sequence number.

            391827465 -> FIN

        Therefore:

            ACK = 391827466

        Both directions are now closed.
    */

    TCPHeader final_ack{};

    final_ack.source_port = 50000;
    final_ack.destination_port = 80;

    final_ack.sequence_number = 2847361948;
    final_ack.acknowledgement_number = 391827466;

    final_ack.data_offset = 5;
    final_ack.flags = ACK;

    final_ack.window_size = 65535;
    final_ack.checksum = 0;
    final_ack.urgent_pointer = 0;

    std::cout << "CLIENT -> SERVER\n";
    std::cout << "FINAL ACK\n\n";


    return 0;
}
```