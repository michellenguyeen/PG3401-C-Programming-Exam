/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 5
KANDIDATNR.:	14
BESKRIVELSE:	HEADERFIL FOR PROTOCOL.C
					KONSTANTER OG FUNKSJONSDEKLARASJONER

----------------------------------------------------------------------*/

#ifndef PROTOCOL_H
#define PROTOCOL_H

#include "ewpdef.h"

/*** Konstanter *******************************************************/
#define MAX_FILENAME 50 		/* Max lengde paa filnavn */
#define HEADER_SIZE sizeof(struct EWA_EXAM25_TASK5_PROTOCOL_SIZEHEADER)

/*** Funksjonsdeklarasjoner *******************************************/
int HandleClient (int iClientSocket, char *pszId, int *piRun);

#endif

/*** SLUTT PAA FIL - protocol.h ***************************************/
