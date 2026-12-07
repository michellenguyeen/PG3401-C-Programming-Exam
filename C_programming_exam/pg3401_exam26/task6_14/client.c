/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 6
KANDIDATNR.:	14
BESKRIVELSE:	FUNKSJON FOR TCP-KLIENT
					OPPRETTER SOCKET OG KOBLE TIL EWA SIN SERVER

----------------------------------------------------------------------*/

/*** Standard C biblioteker *******************************************/
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/*** Socket biblioteker ***********************************************/
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/*** Header filer *****************************************************/
#include "client.h"

/**********************************************************************/
/*** SOCKETFUNKSJON ***************************************************/
/**********************************************************************/

/*** Opprette klientsocket og koble til EWA's server */
int CreateClientSocket (int iPort, const char *pszIp) {
	int iSocket = 0;
	int iConnect = 0;
	struct sockaddr_in saServer;
	
	/* Opprett TCP-socket med IPv4 */
	iSocket = socket(AF_INET, SOCK_STREAM, 0);
	
	if (iSocket < 0) {
		perror("ERROR: socket() feilet");
		return -1;
	}
	
	/* Nullstill og sett opp serveradresse */
	memset(&saServer, 0, sizeof(saServer));
	saServer.sin_family = AF_INET;
	saServer.sin_port = htons(iPort);
	
	/* Konvertere IP-streng til binary adresse */
	if (inet_pton(AF_INET, pszIp, &saServer.sin_addr) <= 0) {
		printf("ERROR: Ugyldig IP-adresse: %s\n", pszIp);
		close(iSocket);
		return -1;
	}
	
	/* Koble til EWA's server */
	iConnect = connect(iSocket, (struct sockaddr *) &saServer, sizeof(saServer));
	
	if (iConnect < 0) {
		perror("ERROR: connect() feilet");
		close(iSocket);
		return -1;
	}
	printf("- Koblet til server: %s\n", pszIp);
	printf("- Port: %d\n", iPort);
	return iSocket;
}

/*** SLUTT PAA FIL - client.c *****************************************/
