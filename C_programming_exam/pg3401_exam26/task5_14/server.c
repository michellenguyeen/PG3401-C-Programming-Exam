/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 5
KANDIDATNR.:	14
BESKRIVELSE:	FUNKSJONER FOR TCP-SERVER
					OPPRETTER SOCKET, BINDER TIL PORT, AKSEPTERER TILKOBLING
					AV KLIENTER.

----------------------------------------------------------------------*/

/*** Standard C biblioteker *******************************************/
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/*** Socket biblioteker ***********************************************/
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/*** Headerfil ********************************************************/
#include "server.h"

/**********************************************************************/
/*** SOCKET FUNKSJONER ************************************************/
/**********************************************************************/

/*** Opprette server-socket, bind til port og start lyttingen *********/
int CreateServerSocket (int iPort) {
	int iSocket = 0;
	struct sockaddr_in saServer;
	
	/* Opprett TCP-socket med IPv4 */
	iSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (iSocket < 0) {
		perror("ERROR: socket() feilet");
		return -1;
	}
	
	/* Nullstill og Sett opp serveradresse */
	memset(&saServer, 0, sizeof(saServer));
	saServer.sin_family = AF_INET;
	saServer.sin_port = htons(iPort);
	saServer.sin_addr.s_addr = INADDR_ANY;
	
	/* Bind socket til port */
	if (bind(iSocket, (struct sockaddr *) &saServer, sizeof(saServer)) < 0) {
		perror("ERROR: bind() feilet");
		close(iSocket);
		return -1;
	}
	
	/* Start lytting med max 5 tilkoblinger som venter */
	if (listen(iSocket, MAX_CLIENTS) < 0) {
		perror("ERROR: listen() feilet");
		close(iSocket);
		return -1;
	}
	return iSocket;
}

/*** Aksepter tilkobling av klient *************************************/
int AcceptClient (int iServerSocket) {
	struct sockaddr_in saClient;
	socklen_t iLen = sizeof(saClient);
	int iClientSocket = 0;
	
	memset(&saClient, 0, sizeof(saClient));
	
	/* Aksepter tilkobling fra klient */
	/* Returner nytt socket brukt for lesing og skriving */
	iClientSocket = accept(iServerSocket, (struct sockaddr *) &saClient, &iLen);
	
	if (iClientSocket < 0) {
		perror("ERROR: accept() feilet");
		return -1;
	}
	
	printf("- Klient tilkoblet: %s\n", inet_ntoa(saClient.sin_addr));
	
	return iClientSocket;
}

/*** SLUTT PAA FIL - server.c *****************************************/
