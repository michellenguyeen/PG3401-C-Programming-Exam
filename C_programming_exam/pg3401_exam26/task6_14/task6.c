/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 6
KANDIDATNR.:	14
BESKRIVELSE:	HOVEDFUNKSJON OPPGAVE 6
					LESER PORT OG IP FRA KOMMANDOLINJE, KOBLE TIL EWA SERVER
					OG STARTER MOTTAK AV FIL VIA PROTOCOL.C
					KJOR: ./task6 -server 127.0.0.1 -port <port>

----------------------------------------------------------------------*/

/*** Standard C biblioteker *******************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/*** Socket biblioteker ***********************************************/
#include <netinet/in.h>
#include <arpa/inet.h>

/*** Header filer *****************************************************/
#include "client.h"
#include "protocol.h"

/*** For bedre lesbarhet **********************************************/
#define FALSE 0

/**********************************************************************/
/*** HOVEDFUNKSJON ****************************************************/
/**********************************************************************/

int main (int iArgc, char *apszArgv[]) {
	int iPort = 0;						/* Portnummer fra kommandolinje */
	int iSocket = 0;					/* Klient socket */
	int i = 0;							/* Tellevariabel for parsing */
	char szIp[IP_SIZE] = {0};		/* IP-adresse fra kommandolinje */
	struct in_addr stAddr;			/* Brukes kun for aa validere om
												IP-adresse er gyldig format */
	
	/* Velkomstmelding */
	puts("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~~ TASK 6 ~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~ TCP KLIENT ~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~ TCP-OVER-TCP PROTOKOLL ~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~~  ***  ~~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~ * n n * ~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~ *  u  * ~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~~~ *** ~~~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	
	/* Sjekke for riktig antall argumenter */
	if (iArgc != 5) {
		puts("ERROR: Feil antall argumenter");
		printf("Vennligst bruk: %s -server <ip> -port <port>\n", apszArgv[0]);
		puts("F.eks.: ./task6 -server 127.0.0.1 -port 42145");
		return 1;
	}
	
	/* Parse argumenter fra kommandolinje, les -server og -port flagg */
	for (i = 0; i < iArgc - 1; i++) {
		if (strcmp(apszArgv[i], "-port") == 0) {
			iPort = atoi(apszArgv[i + 1]);
		} else if (strcmp(apszArgv[i], "-server") == 0) {
			strncpy(szIp, apszArgv[i + 1], IP_SIZE - 1);
			szIp[IP_SIZE - 1] = '\0';
		}
	}
	
	/* Validere portnummer - Port er 16bit tall saa 0 til 65535 */
	if (iPort <= 0 || iPort > 65535) {
		printf("ERROR: Ugyldig portnummer: %d\n", iPort);
		return 1;
	}
	
	/* Validere IP-adresse ikke er tom */
	if (strlen(szIp) == 0) {
		puts("ERROR: IP-adresse mangler");
		return 1;
	}
	
	/* Sjekke om IP-adresse har gyldig format for tilkobling skjer */
	if (inet_pton(AF_INET, szIp, &stAddr) <= 0) {
		printf("ERROR: Ugyldig IP-adresse: %s\n", szIp);
		return 1;
	}
	
	printf("- Server IP: %s\n", szIp);
	printf("- Port: %d\n\n", iPort);
	
	/* Koble til EWA sin server */
	iSocket = CreateClientSocket(iPort, szIp);
	if (iSocket < 0) {
		puts("ERROR: Kunne ikke koble til serveren");
		return 1;
	}
	
	/* Motta EWA sin fil */
	if (ReceiveFile(iSocket) == FALSE) {
		puts("ERROR: Kunne ikke motta fil");
		close(iSocket);
		return 1;
	}
	close(iSocket); /* Lukk socket */
	puts("\n~ ~ ~ ~ Programmet er ferdig! ~ ~ ~ ~");
	puts("~*~*~*~ TAKK FOR MEG, EWA! ~*~*~*~");
	puts("~*~*~*~ GOD SOMMER! :-D ~*~*~*~");
	return 0;
}

/*** SLUTT PAA FIL task6.c ******************************************/
