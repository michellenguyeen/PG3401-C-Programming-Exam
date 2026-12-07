/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 5
KANDIDATNR.:	14
BESKRIVELSE:	HOVEDFUNKSJON OPPGAVE 5
					STARTER TCP-SERVER OG TAR IMOT EWA.
					KJOR: ./task5 -port <port> -id <navn>
					(Hvis sudo, kjor f.eks port 25)
					(Hvis ikke sudo, kjor f.eks port 2525)

----------------------------------------------------------------------*/

/*** Standard C biblioteker *******************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

/*** Socket biblioteker ***********************************************/
#include <sys/socket.h>

/*** Headerfil ********************************************************/
#include "protocol.h"
#include "server.h"
#include "ewpdef.h"

/* Definerer TRUE for bedre lesbarhet */
#define TRUE 1

/**********************************************************************/
/*** HOVEDFUNKSJON ****************************************************/
/**********************************************************************/

int main (int iArgc, char *apszArgv[]) {
	int iPort = 0;							/* Portnummer fra kommandeolinje */
	int iRunning = TRUE;						/* Flagg - 1 aka server kjorer */
	int iServerSocket = 0;				/* Socket for server */
	int iClientSocket = 0;				/* Socket for klienttilkobling */
	int i = 0;								/* Tellevariabel for argumentparsing */
	char szId[MAX_ID_LEN] = {0};		/* Server-ID fra kommandolinje */
	
	/* Velkomstmelding */
	puts("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~ TASK 5 ~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~ TCP-SERVER ~~~~~~~~~~~~~~");
	puts("~~~~~~~~ SMTP INSPIRERT PROTOKOLL ~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~ ******* ~~~~~~~ ** ** ~~");
	puts("~~~~~~~~~~~~~~~ *       * ~~~~~ ******* ~");
	puts("~~~~~~~~~~~~~~ *   ^ ^   * ~~~~~ ***** ~~");
	puts("~~~~ ** ** ~~~ *    '    * ~~~~~~~ * ~~~~");
	puts("~~~ ******* ~~ *    U    * ~~~~~~~~~~~~~~");
	puts("~~~~ ***** ~~~~ *       * ~~~~~~~~~~~~~~~");
	puts("~~~~~~ * ~~~~~~~ ******* ~~~~~~~~~~~~~~~~");
	puts("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
	
	/* Sjekk at programmet har riktige argumenter */
	if (iArgc != 5) {
		puts("ERROR: Feil antall argumenter gitt til programmet!");
		printf("Vennligst bruk %s -port <port> -id <navn>\n", apszArgv[0]);
		puts("Eks.: ./task5 -port 2525 -id SmtpTest");
		return 1;
	}
	
	/* Loop sjekker flagg og gjor programmet fleksibelt og robust */
	/* Leser -port og -id fra kommandolinje */
	for (i = 1; i < iArgc - 1; i++) {
		if (strcmp(apszArgv[i], "-port") == 0) {
			iPort = atoi(apszArgv[i + 1]); /* Konvertere streng til heltall */
		} else if 
			(strcmp(apszArgv[i], "-id") == 0) {
				/* unngaa bufferoverflow med strncpy */
				strncpy(szId, apszArgv[i + 1], MAX_ID_LEN - 1);
				szId[MAX_ID_LEN - 1] = '\0';
			}
	}
		
	/* Valider om portnummer er gyldig */
	/* Kjor med en port over 1024 (hvis uten sudo) eks. 2525 */
	if (iPort <= 0 || iPort > 65535) {
		printf("ERROR: Ugyldig portnummer: %d\n", iPort);
		return 1;
	}
	
	/* Valider at server-ID ikke er tom */
	if (strlen(szId) == 0) {
		puts("ERROR: Server-ID mangler");
		return 1;
	}
	printf("- Portnummer: %d\n", iPort);
	printf("- Server-ID: %s\n\n", szId);
		
	/* Opprett server socket og kall CreateServerSocket() fra server.c */
	iServerSocket = CreateServerSocket(iPort);
	if (iServerSocket < 0) {
		puts("ERROR: Kunne ikke starte serveren");
		return 1;
	}
	printf("- Server lytter paa port %d\n", iPort);
	puts("- Venter paa tilkobling fra EWA...\n");
		
	/* Loop til HandleClient og sett iRunning til 0 ved QUIT */
	while (iRunning) {
			
		/* Vent og aksepter tilkobling av klient - kall AcceptClient() i server.c */
		iClientSocket = AcceptClient(iServerSocket);
		if (iClientSocket < 0) {
			continue;
		}
			
		/* Haandter klientsesjon og kall paa HandleClient() fra protocol.c */
		HandleClient(iClientSocket, szId, &iRunning);
			
		/* Lukk klientsocket etter sesjon er ferdig */
		close(iClientSocket);
	}
		
	/* Lukk serversocket og avslutt */
	puts("- Serveren er lukket. Paa gjensyn! :-)");
	close(iServerSocket);
	return 0;
}

/*** SLUTT PAA FIL - task5.c ******************************************/
