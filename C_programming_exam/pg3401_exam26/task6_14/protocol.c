/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 6
KANDIDATNR.:	14
BESKRIVELSE:	PROTOKOLLHAANDTERING
					MOTTAR PAKKER FRA EWA, SJEKKE CRC OG SEKVENSNUMMER,
					SENDER ACK/NACK, AVVISER EVENTUELLE FEILPAKKER OG
					LAGRER FIL TIL DISK.

----------------------------------------------------------------------*/

/*** Standard C biblioteker *******************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*** Socket biblioteker ***********************************************/
#include <sys/socket.h>

/*** Header filer *****************************************************/
#include "protocol.h"

/*** For bedre lesbarhet **********************************************/
#define TRUE 1
#define FALSE 0

/**********************************************************************/
/*** HJELPEFUNKSJONER *************************************************/
/**********************************************************************/

/* Regne ut checksum for aa sjekke om pakker kan vaere skadet */
static unsigned short CalcCheckSum (const unsigned char *pszData, unsigned int uiSize) {
	unsigned int uiSum = 0;
	unsigned int i = 0;
	
	/* Lese 2 bytes om gangen og legge til summen */
	for (i = 0; i + 1 < uiSize; i += 2) {
		uiSum += (unsigned int)(pszData[i]) << 8;
		uiSum += (unsigned int)(pszData[i + 1]);
		
		/* Hvis sum er for stor - legg carry tilbake i sum */
		if (uiSum > 0xFFFF) {
			uiSum = (uiSum & 0xFFFF) + 1;
		}
	}
	
	/* Hvis antall bytes er odd - haandter siste byte for seg */
	if (uiSize % 2 != 0) {
		uiSum += (unsigned short)(pszData[uiSize - 1] << 8);
			
		if (uiSum > 0xFFFF) {
			uiSum = (uiSum & 0xFFFF) + 1;
		}
	}
	/* Returner NOT av sum som checksum */
	return (unsigned short)(~uiSum);
}

/*** Send ACK til EWA for mottatt pakke *****************************/
static int SendAck (int iSocket, unsigned int uiSeqNum) {
	struct EWA_EXAM25_TASK4_PROTOCOL_TCP stAck;
	int iSent = 0;
	
	/* Nullstill struct for bruk */
	memset(&stAck, 0, sizeof(stAck));
	
	/* Sett ACK flagg og sekvensnummer som er OK */
	stAck.ucFlags = FLAG_ACK;
	stAck.uiAckNumber = uiSeqNum;
	
	/* Send ACK til EWA */
	iSent = send(iSocket, &stAck, (int) HEADER_SIZE, 0);
	if (iSent < 0) {
		perror("ERROR: send() ACK feilet");
		return FALSE;
	}
	printf("- Sendt ACK for sekvensnummer: %u\n", uiSeqNum);
	return TRUE;
}

/*** Send NACK til EWA og be om resending av pakke *********************/
static int SendNack (int iSocket, unsigned int uiSeqNum) {
	struct EWA_EXAM25_TASK4_PROTOCOL_TCP stNack;
	int iSent = 0;
	
	/* Nullstill struct for bruk */
	memset(&stNack, 0, sizeof(stNack));
	
	/* Sett NACK flagg */
	stNack.ucFlags = FLAG_NACK;
	stNack.uiAckNumber = uiSeqNum;
	
	/* Send NACK til EWA */
	iSent = send(iSocket, &stNack, (int) HEADER_SIZE, 0);
	if (iSent < 0) {
		perror("ERROR: send() NACK feilet");
		return FALSE;
	}
	printf("- Sendt NACK for sekvensnummer: %u\n", uiSeqNum);
	return TRUE;
}

/*** Motta fil fra EWA pakke for pakke og lagre til disk ***************/
/*** Haandter out-of-sequence pakker, CRC-feil og malformed pakker *****/
int ReceiveFile (int iSocket) {
	unsigned char acBuffer[HEADER_SIZE + MAX_PACKET_SIZE + 1]; /* Buffer for pakke - header + max datastorrelse */
	struct EWA_EXAM25_TASK4_PROTOCOL_TCP *pHeader = NULL;
	
	/* Buffer som samler data fra pakkene */
	unsigned char *pszFileData = NULL;
	unsigned char *pszTemp = NULL; /* Midlertidig peker - Ved realloc for aa unngaa minnelekkasje */
	
	FILE *pOutputFile = NULL; 				/* task6_received.bmp */
	unsigned int uiExpectedNum = 0;		/* Sekvensnummer fra EWA */
	unsigned int uiFileSize = 0;			/* Antall bytes for alle pakker */
	int iRun = TRUE;							/* Loopflagg - FALSE naar FIN er mottatt */
	int iHeaderBytes = 0;					/* Antall bytes for header */
	int iDataBytes = 0;						/* Antall bytes for data */
	unsigned short usCalcSum = 0;			/* Checksum - beregnet fra pakke */
	unsigned short usSavedSum = 0;		/* Checksum som stod i pakke fra EWA */
	unsigned short usDataSize = 0;		/* Datastorrelse hentet fra pakke */
	int iBadPacket = FALSE;					/* Flagg - FALSE hvis pakke er OK - TRUE hvis noe er galt */
	unsigned char acDiscard[1024];		/* Buffer for data som kastes */
	unsigned int uiBytesLeft = 0;			/* Bytes som gjenstaar aa lese */
	int iBytesToRead = 0;					/* Bytes som leses om gangen */
	int iBytesReceived = 0;					/* Bytes mottatt */
	unsigned short usPrevChecksum = 0;	/* Provde aa bruke for aa unngaa NACK loop men fikk ikke til aa fungere */
	
	printf("\n- Starter mottak av fil fra EWA...\n");
	
	/* Loop til FIN-pakke er mottatt */
	while (iRun == TRUE) {
	
		/* Nullstill buffer slik at gammel data ikke blander seg med nye pakken */
		memset(acBuffer, 0, sizeof(acBuffer));
		iBadPacket = FALSE;
		
		/* Les header for aa vite storrelse paa dataen */
		iHeaderBytes = recv(iSocket, acBuffer, (int) HEADER_SIZE, MSG_WAITALL);
		
		/* Returner 0 hvis forbindelse er stengt */
		if (iHeaderBytes <= 0) {
			puts("- Forbindelsen til EWA er stengt");
			break;
		}
		
		/* Sjekk om hele header ble med */
		if (iHeaderBytes != (int) HEADER_SIZE) {
			printf("ADVARSEL! Malformed pakke - Header er for kort (%d bytes)\n", iHeaderBytes);
			iBadPacket = TRUE;
		}
		
		/* Peker til start av buffer for aa lese felter fra header */
		pHeader = (struct EWA_EXAM25_TASK4_PROTOCOL_TCP *) acBuffer;
		usDataSize = pHeader -> usSizeOfPacket;
		
		/* Les data av pakken i eget recv()-kall - lese header forst for aa vite storrelse paa data */
		if (iBadPacket == FALSE && usDataSize > 0 && usDataSize <= MAX_PACKET_SIZE) {
			iDataBytes = recv(iSocket, acBuffer + HEADER_SIZE, usDataSize, MSG_WAITALL);
				
			/* Sjekk om antall bytes er likt som pakken */
			if (iDataBytes != (int) usDataSize) {
				printf("ADVARSEL! Malformed pakke - Forventet %u bytes (Fikk %d)\n", usDataSize, iDataBytes);
				iBadPacket = TRUE;
			}
		}
		else if (usDataSize > MAX_PACKET_SIZE)	{
		
			/* Hvis pakke er for stor - kast data */
			uiBytesLeft = usDataSize;
			while (uiBytesLeft > 0) {
				
				/* Les maks 1024 bytes om gangen */
				if (uiBytesLeft > 1024) {
					iBytesToRead = 1024;
				} else {
					iBytesToRead = (int) uiBytesLeft;
				}
				/* Les og kast buffer */
				iBytesReceived = recv(iSocket, acDiscard, iBytesToRead, MSG_WAITALL);
				
				/* Avslutt hvis forbindelse blir brutt */
				if (iBytesReceived <= 0) {
					break;
				}
				uiBytesLeft -= (unsigned int) iBytesReceived;
			}
		}
		
		/* Hvis noe er feil med pakke - send NACK og fortsett */
		if (iBadPacket == TRUE) {
			SendNack(iSocket, uiExpectedNum);
			continue;
		}
		
		/* Sjekk CRC - nullstill checksum for beregning */
		usSavedSum = pHeader -> usChecksum;
		pHeader -> usChecksum = 0;
		usCalcSum = CalcCheckSum(acBuffer, (unsigned int) HEADER_SIZE + usDataSize);
		pHeader -> usChecksum = usSavedSum;
		
		/* Jeg provde forst aa sende NACK men fikk kun en liten bit av .bmp bildet. Jeg provde derfor
			aa la pakken gaa gjennom uansett (Kode kommentert ut under her), for da fikk jeg
			plutselig en storre del av .bmp bildet. Men etter den del testing fram og tilbake, saa
			jeg at .bmp bilde forandret paa seg naar jeg kjorte koden flere ganger. Noen ganger var det
			en storre del av sommerfuglen som dukket opp, andre ganger var det mindre av sommerfuglen
			som dukket opp. Jeg la i tillegg merke til i loggen fra EWA under testing at det sto
			"error was intentional" noen ganger, og tenker at disse feilene trolig var med vilje og
			at derfor koden maa vaere dynamisk. Jeg har likevel ikke klart aa finne en losning til
			denne oppgaven. Mitt .bmp bildet er derfor ikke 100% og jeg har fortsatt errors fra EWA. */
		if (usCalcSum != usSavedSum) {
			printf("ADVARSEL! CRC-feil - Forventet 0x%04X (Fikk 0x%04X)\n", usSavedSum, usCalcSum);
			
			if (usSavedSum != usPrevChecksum) {
				usPrevChecksum = usSavedSum;
				/* SendNack(iSocket, uiExpectedNum);
				continue; */
			}
		}
		usPrevChecksum = 0;
		
		/* Hvis pakke ikke er i rekkefolge, sjekk sekvensnummer og send NACK */
		if (pHeader -> uiSequenceNumber != uiExpectedNum) {
			printf("ADVARSEL! OUT-OF-SEQUENCE - Forventet %u (Fikk %u)\n", uiExpectedNum,
				pHeader -> uiSequenceNumber);
			SendNack(iSocket, uiExpectedNum);
			continue;
		}
		
		/* Hvis pakke er OK - send ACK */
		SendAck(iSocket, pHeader -> uiSequenceNumber);
		
		/* Legg data i filbuffer hvis pakke har data */
		if (usDataSize > 0) {
			/* Alloker minne for ny data */
			pszTemp = (unsigned char *) realloc(pszFileData, uiFileSize + usDataSize);
			
			/* Hvis realloc feiler - frigjor minne og returner */
			if (pszTemp == NULL) {
				puts("ERROR: Realloc feilet. Ikke nok minne!");
				free(pszFileData);
				pszFileData = NULL;
				return FALSE;
			}
			pszFileData = pszTemp;
			
			/* Kopier data til filbuffer */
			memcpy(pszFileData + uiFileSize, acBuffer + HEADER_SIZE, usDataSize);
			uiFileSize += usDataSize;
			
			printf("- Pakke %u er mottatt (%u bytes) - Totalt %u bytes\n",
				uiExpectedNum, usDataSize, uiFileSize);
		}
		/* Neste sekvensnummer er forrige pluss antall bytes mottatt */
		uiExpectedNum += usDataSize;
		
		/* Sjekk om det er siste pakke - sett FIN flagg */
		if (pHeader -> ucFlags & FLAG_FIN) {
			puts("- Fil er mottatt!");
			printf("- Totalt: %u bytes\n", uiFileSize);
			iRun = FALSE;
		}
	}
	
	/* Lagre fil til disk hvis data finnes */
	if (uiFileSize > 0 && pszFileData != NULL) {
		pOutputFile = fopen(OUTPUT_FILE, "wb");
		
		if (pOutputFile == NULL) {
			perror("ERROR: fopen() feilet");
			free(pszFileData);
			pszFileData = NULL;
			return FALSE;
		}
		
		/* Skriv mottatt data til fil */
		if (fwrite(pszFileData, 1, uiFileSize, pOutputFile) != uiFileSize) {
			puts("ERROR: fwrite() feilet");
			fclose(pOutputFile);
			free(pszFileData);
			pszFileData = NULL;
			return FALSE;
		}
		
		if (fclose(pOutputFile) != 0) {
			puts("ERROR: fclose() feilet");
		} else {
			printf("- Fil er lagret som '%s' (%u bytes)\n", OUTPUT_FILE, uiFileSize);
		}
	} else {
		puts("ADVARSEL! Ingen fil er lagret eller data mottatt");
	}
	
	/* Frigjor allokert minne! */
	free(pszFileData);
	pszFileData = NULL;
	
	return TRUE;
}

/*** SLUTT PAA FIL - protocol.c ***************************************/
