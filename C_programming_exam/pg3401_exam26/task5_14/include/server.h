/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 5
KANDIDATNR.:	14
BESKRIVELSE:	HEADERFIL FOR SERVER.C
					KONSTANTER OG FUNKSJONSDEKLARASJONER FOR TCP SERVEREN

----------------------------------------------------------------------*/

#ifndef SERVER_H
#define SERVER_H

/*** Konstanter *******************************************************/
#define MAX_CLIENTS 5 		/* Max tilkoblinger som venter */
#define MAX_ID_LEN 64		/* Max lengde paa server-id */

/*** Funksjonsdeklarasjoner ********************************************/
int CreateServerSocket (int iPort);
int AcceptClient (int iServerSocket);

#endif

/*** SLUTT PAA FIL - server.h *****************************************/
