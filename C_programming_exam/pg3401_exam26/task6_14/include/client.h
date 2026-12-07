/*-------------------------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 6
KANDIDATNR.:	14
BESKRIVELSE:	HEADERFIL FOR CLIENT.C

-------------------------------------------------------------------------------------*/

#ifndef CLIENT_H
#define CLIENT_H

/*** Konstanter **********************************************************************/
#define IP_SIZE 16

/*** Funksjonsdeklarasjoner **********************************************************/
int CreateClientSocket (int iPort, const char *pszIp);

#endif

/*** SLUTT PA FIL client.h ***********************************************************/
