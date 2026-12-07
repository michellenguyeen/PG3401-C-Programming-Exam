/*-------------------------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 6
KANDIDATNR.:	14
BESKRIVELSE:	HEADERFIL FOR PROTOCOL.C

-------------------------------------------------------------------------------------*/

#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "ewpdef.h"

/*** Flaggverdier ********************************************************************/
#define FLAG_FIN 0x01 			/* Valgt aa bruke samme verdi som standard TCP */
#define FLAG_ACK 0x10			/* Valgt aa bruke samme verdi som standard TCP */
#define FLAG_NACK 0x20

/*** Konstanter **********************************************************************/
/* EWA sin ewpdef.h fil for oppg. 6 staar "task4" saa jeg lot det stå urort */
#define HEADER_SIZE (sizeof(struct EWA_EXAM25_TASK4_PROTOCOL_TCP) - 1)
#define MAX_PACKET_SIZE 65535
#define OUTPUT_FILE "task6_received.bmp"

/*** Funksjonsdeklarasjoner **********************************************************/
int ReceiveFile (int iSocket);

#endif

/*** SLUTT PAA FIL - protocol.h ******************************************************/
