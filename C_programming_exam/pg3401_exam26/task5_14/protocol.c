/*----------------------------------------------------------------------

PROSJEKT:		PG3401 EKSAMEN - VAAR 2026 - OPPGAVE 5
KANDIDATNR.:	14
BESKRIVELSE:	PROTOKOLL LOGIKK FOR SMTP INSPIRERT TCP-SERVER
					HAANDTERER MELDINGSTYPER FRA EWPDEF.H

----------------------------------------------------------------------*/

/*** Standard C biblioteker *******************************************/
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>

/*** Socket biblioteker ***********************************************/
#include <sys/socket.h>

/*** Headerfil ********************************************************/
#include "protocol.h"
#include "ewpdef.h"

/*** Definerer TRUE og FALSE - bedre lesbarhet ************************/
#define TRUE 1
#define FALSE 0

/*** Statiske hjelpefunksjoner - internt i denne filen ****************/
static int ReadCommand (int iClientSocket, char *pszComm, int iMaxLen);
static int SendReply (int iClientSocket, char *pszCode, char *pszMessage);
static int ValidateFile (char *pszFileName);
static int HandleHelo (int iClientSocket);
static int HandleMailFrom (int iClientSocket);
static int HandleRcptTo (int iClientSocket);
static int HandleData (int iClientSocket, char *pszFileName, int *piTransfer);
static int HandleTransfer (int iClientSocket, char *pszFileName);
static int HandleQuit (int iClientSocket);

/**********************************************************************/
/*** HJELPEFUNKSJONER *************************************************/
/**********************************************************************/

/*** Bruker struct fra ewpdef.h ***************************************/
/*** Fyller inn EWP magic number, str 0064 og skilletegn | ************/
/*** send() for aa sende struct over socket ***************************/
static int SendReply (int iClientSocket, char *pszCode, char *pszMessage) {
	struct EWA_EXAM25_TASK5_PROTOCOL_SERVERREPLY stReply;
	
	memset(&stReply, 0, sizeof(stReply));
	
	/* Fyll inn header med magic number, storrelse og skilletegn */
	memcpy(stReply.stHead.acMagicNumber, "EWP", 3);
	memcpy(stReply.stHead.acDataSize, "0064", 4);
	stReply.stHead.acDelimeter[0] = '|';
	
	/* Statuskode, mellomrom og melding */
	memcpy(stReply.acStatusCode, pszCode, 3);
	stReply.acHardSpace[0] = 0x20;
	strncpy(stReply.acFormattedString, pszMessage, 50);
	stReply.acFormattedString[50] = '\0';
	stReply.acHardZero[0] = '\0';
	
	/* Send svar til klient */
	if (send(iClientSocket, &stReply, sizeof(stReply), 0) != (int)sizeof(stReply)) {
		perror("ERROR: send() feilet");
		return -1;
	}
	printf("- Sendt %s: %s\n", pszCode, pszMessage);
	return 0;
}

/*** Les meldingsheader og identifiser kommando ******************************/
/* Se paa data uten aa lese ut av bufferet med MSG_PEEK */
/* Validerer magic number og skilletegn for kommando leses */
/* Returnerer -1 hvis ugyldig data for aa unngaa ondsinnede meldinger */
static int ReadCommand (int iClientSocket, char *pszComm, int iMaxLen) {
	char acPeek[16] = {0};
	char acCmd[5] = {0};
	struct EWA_EXAM25_TASK5_PROTOCOL_SIZEHEADER stHeader;
	
	memset(&stHeader, 0, sizeof(stHeader));
	
	/* Peek paa header - 4 bytes fra kommando */
	if (recv(iClientSocket, acPeek, HEADER_SIZE + 4, MSG_PEEK) != (int)(HEADER_SIZE + 4)) {
		puts("ERROR: Kunne ikke lese header");
		return -1;
	}
	/* Kopier header og kommando fra peekbuffer */
	memcpy(&stHeader, acPeek, HEADER_SIZE);
	memcpy(acCmd, acPeek + HEADER_SIZE, 4);
	
	/* Valider magic number for sikkerhet mot ugyldig/ondsinnet data */
	if (strncmp(stHeader.acMagicNumber, "EWP", 3) != 0) {
		printf("ERROR: Feil magic number: %.3s\n", stHeader.acMagicNumber);
		return -1;
	}
	
	/* Valider skilletegn | */
	if (stHeader.acDelimeter[0] != '|') {
		printf("ERROR: Feil delimeter: %c\n", stHeader.acDelimeter[0]);
		return -1;
	}
	
	/* Sett kommandoer og kopier til outputbuffer */
	if (strncmp(acCmd, "HELO", 4) == 0) strncpy(pszComm, "HELO", iMaxLen);
	else if (strncmp(acCmd, "MAIL", 4) == 0) strncpy(pszComm, "MAIL", iMaxLen);
	else if (strncmp(acCmd, "RCPT", 4) == 0) strncpy(pszComm, "RCPT", iMaxLen);
	else if (strncmp(acCmd, "DATA", 4) == 0) strncpy(pszComm, "DATA", iMaxLen);
	else if (strncmp(acCmd, "QUIT", 4) == 0) strncpy(pszComm, "QUIT", iMaxLen);
	else {
		printf("ERROR: Ukjent kommando: %.4s\n", acCmd);
		return -1;
	}
	printf("- Kommando mottatt: %s\n", pszComm);
	return 0;
}

/*** Valider navn paa fil for sikkerhet mot path traversal ************/
/* Sjekker lengde, ugyldig tegn, path-tegn og filendelse .eml */
static int ValidateFile (char *pszFileName) {
	int i = 0;
	int iLen = 0;
	int iDot = 0;
	
	iLen = strlen(pszFileName);
	
	/* Sjekk at filnavn ikke er tomt eller for langt */
	if (iLen == 0 || iLen >= MAX_FILENAME) {
		printf("ERROR: Ugyldig filnavn lengde: %d\n", iLen);
		return FALSE;
	}
	
	/* Sikkerhet mot path traversal angrep */
	/* Blokkerer ../ o.l */
	if (strstr(pszFileName, "..") || strstr(pszFileName, "/") || strstr(pszFileName, "\\")) {
		puts("ERROR: Filnavn inneholder banetegn");
		return FALSE;
	}
	
	/* Tell punktum - maa vaere noyaktig ett punktum */
	for (i = 0; pszFileName[i] != '\0'; i++) {
		if (pszFileName[i] == '.') iDot++;
	}
	
	if (iDot != 1) {
		printf("ERROR: Filnavn maa inneholde ett punktum (fant %d)\n", iDot);
		return FALSE;
	}
	
	/* Sjekk at filnavnet slutter paa .eml */
	if (iLen < 5 || strcmp(pszFileName + iLen - 4, ".eml") != 0) {
		puts("ERROR: Filenavn maa ende paa .eml");
		return FALSE;
	}
	
	/* Sjekk at tegn for .eml er a-z/A-Z/0-9/-/_ */
	for (i = 0; i < iLen - 4; i++) {
		if (!isalnum((unsigned char) pszFileName[i]) &&
				pszFileName[i] != '-' && pszFileName[i] != '_') {
			printf("ERROR: Ugyldig tegn: '%c'\n", pszFileName[i]);
			return FALSE;
		}
	}
	return TRUE;
}

/**********************************************************************/
/*** MELDINGSHAANDTERING **********************************************/
/**********************************************************************/

/*** Haandter HELO ****************************************************/
static int HandleHelo (int iClientSocket) {
	struct EWA_EXAM25_TASK5_PROTOCOL_CLIENTHELO stHelo;
	char acMsg[50] = {0};
	char szReply[51] = {0};
	char szTemp[128] = {0};
	char *pszName = NULL;
	char *pszIP = NULL;
	
	memset(&stHelo, 0, sizeof(stHelo));
	
	/* Les HELO fra klient */
	if (recv(iClientSocket, &stHelo, sizeof(stHelo), 0) != (int) sizeof(stHelo)) {
		puts("ERROR: Kunne ikke lese HELO");
		return -1;
	}
	
	/* Valider at kommando er HELO */
	if (strncmp(stHelo.acCommand, "HELO", 4) != 0) {
		printf("ERROR: HELO er forventet, fikk: %.4s\n", stHelo.acCommand);
		return -1;
	}
	
	/* Parse brukernavn og IP - format: brukernavn.IP */
	memcpy(acMsg, stHelo.acFormattedString, sizeof(stHelo.acFormattedString));
	pszName = strtok(acMsg, ".");
	pszIP = strtok(NULL, "");
	
	/* Bygg svar med klienten sin brukernavn og IP */
	if (pszName != NULL && pszIP != NULL) {
		sprintf(szTemp, "%s Hello %s", pszIP, pszName);
		strncpy(szReply, szTemp, 50);
		szReply[50] = '\0';
	} else {
		strncpy(szReply, "127.0.0.1 Hello", 50);
	}
	return SendReply(iClientSocket, "250", szReply);
}

/*** Haandter MAIL FROM ***********************************************/
static int HandleMailFrom (int iClientSocket) {
	struct EWA_EXAM25_TASK5_PROTOCOL_MAILFROM stMailFrom;
	char acMsg[44] = {0};
	char acEmail[44] = {0};
	char szReply[51] = {0};
	char szTemp[128] = {0};
	char *pszStart = NULL;
	char *pszEnd = NULL;
	int iLen = 0;
	
	memset(&stMailFrom, 0, sizeof(stMailFrom));
	
	/* Les MAIL FROM fra klient */
	if (recv(iClientSocket, &stMailFrom, sizeof(stMailFrom), 0) != (int) sizeof(stMailFrom)) {
		puts("ERROR: Kunne ikke lese MAIL FROM");
		return -1;
	}
	
	/* Valider at kommando er MAIL FROM: */
	if (strncmp(stMailFrom.acCommand, "MAIL FROM:", 10) != 0) {
		printf("ERROR: MAIL FROM er forventet, fikk: %.10s\n", stMailFrom.acCommand);
		return -1;
	}
	
	/* Kopier epost fra melding */
	memcpy(acMsg, stMailFrom.acFormattedString, sizeof(stMailFrom.acFormattedString));
	
	/* Valider at epost er i format <epost@domene.no> */
	/* Sjekk at < og > finnes og at < kommer for > */
	pszStart = strchr(acMsg, '<');
	pszEnd = strchr(acMsg, '>');
	
	if (pszStart == NULL || pszEnd == NULL || pszStart >= pszEnd) {
		return SendReply(iClientSocket, "500", "Syntaksfeil i adresse");
	}
	
	/* Hent epost mellom < > */
	iLen = pszEnd - pszStart - 1;
	strncpy(acEmail, pszStart + 1, iLen);
	acEmail[iLen] = '\0';
	
	sprintf(szTemp, "Sender ok: %s", acEmail);
	strncpy(szReply, szTemp, 50);
	szReply[50] = '\0';
	return SendReply(iClientSocket, "250", szReply);
}

/*** Haandter RCPT TO *************************************************/
static int HandleRcptTo (int iClientSocket) {
	struct EWA_EXAM25_TASK5_PROTOCOL_RCPTTO stRcptTo;
	char acMsg[46] = {0};
	char acEmail[46] = {0};
	char szReply[51] = {0};
	char szTemp[128] = {0};
	char *pszStart = NULL;
	char *pszEnd = NULL;
	int iLen = 0;
	
	memset(&stRcptTo, 0, sizeof(stRcptTo));
	
	/* Les RCPT TO melding fra klient */
	if (recv(iClientSocket, &stRcptTo, sizeof(stRcptTo), 0) != (int) sizeof(stRcptTo)) {
		puts("ERROR: Kunne ikke lese RCPT TO");
		return -1;
	}
	
	/* Valider at kommando er RCPT TO: */
	if (strncmp(stRcptTo.acCommand, "RCPT TO:", 8) != 0) {
		printf("ERROR: RCPT TO er forventet, fikk: %.8s\n", stRcptTo.acCommand);
		return -1;
	}
	
	/* Kopier epost fra melding */
	memcpy(acMsg, stRcptTo.acFormattedString, sizeof(stRcptTo.acFormattedString));
	
	/* Valider at epost er i <epost@domene.no> */
	pszStart = strchr(acMsg, '<');
	pszEnd = strchr(acMsg, '>');
	
	if (pszStart == NULL || pszEnd == NULL || pszStart >= pszEnd) {
		return SendReply(iClientSocket, "500", "Syntaksfeil i adresse");
	}
	
	/* Hent epost mellom < > */
	iLen = pszEnd - pszStart - 1;
	strncpy(acEmail, pszStart + 1, iLen);
	acEmail[iLen] = '\0';
	
	sprintf(szTemp, "Mottaker ok: %s", acEmail);
	strncpy(szReply, szTemp, 50);
	szReply[50] = '\0';
	return SendReply(iClientSocket, "250", szReply);
}

/*** Haandter DATA kommando *******************************************/
static int HandleData (int iClientSocket, char *pszFileName, int *piTransfer) {
	struct EWA_EXAM25_TASK5_PROTOCOL_CLIENTDATACMD stData;
	char acMsg[50] = {0};
	char szReply[51] = {0};
	char szTemp[128] = {0};
	
	memset(&stData, 0, sizeof(stData));
	
	/* Les DATA kommando fra klient */
	if (recv(iClientSocket, &stData, sizeof(stData), 0) != (int) sizeof(stData)) {
		puts("ERROR: Kunne ikke lese DATA");
		return -1;
	}
	
	/* Hent filnavn fra melding */
	memcpy(acMsg, stData.acFormattedString, sizeof(stData.acFormattedString));
	
	if (ValidateFile(acMsg) == TRUE) {
		/* Gyldig filnavn sett overforingsmodus og send 354 */
		strncpy(pszFileName, acMsg, MAX_FILENAME - 1);
		pszFileName[MAX_FILENAME - 1] = '\0';
		*piTransfer = TRUE;
		sprintf(szTemp, "Klar for: %s", acMsg);
		strncpy(szReply, szTemp, 50);
		szReply[50] = '\0';
		return SendReply(iClientSocket, "354", szReply);
	} else {
		/* Send 501 vis ugyldig filnavn */
		sprintf(szTemp, "Ugyldig filnavn: %s", acMsg);
		strncpy(szReply, szTemp, 50);
		szReply[50] = '\0';
		return SendReply(iClientSocket, "501", szReply);
	}
}

/*** Haandter filoverforing fra klient ********************************/
static int HandleTransfer (int iClientSocket, char *pszFileName) {
	struct EWA_EXAM25_TASK5_PROTOCOL_SIZEHEADER stHeader;
	char acPeek[16] = {0};
	char *pszContent = NULL;
	char *pszTemp = NULL;
	FILE *pFile = NULL;
	int iBytesRead = 0;
	int iDataSize = 0;
	int iTotal = 0;
	
	memset(&stHeader, 0, sizeof(stHeader));
	
	/* Alloker startbuffer og malloc for dynamisk storrelse */
	pszContent = (char *) malloc(1);
	if (pszContent == NULL) {
		puts("ERROR: Malloc feilet");
		return -1;
	}
	pszContent[0] = '\0';
	
	/* Les data i loop til sluttmarkeringen er funnet */
	while (TRUE) {
		/* Les header for aa finne datastorrelse i neste pakke */
		iBytesRead = recv(iClientSocket, acPeek, HEADER_SIZE, 0);
		if (iBytesRead != (int) HEADER_SIZE) {
			puts("ERROR: Kunne ikke lese transfer header");
			free(pszContent);
			return -1;
		}
		/* Hent datastorrelse fra header som ASCII */
		memcpy(&stHeader, acPeek, HEADER_SIZE);
		iDataSize = atoi(stHeader.acDataSize);
		
		/* Valider datastorrelse (maks 9998 bytes per pakke) */
		if (iDataSize <= 0 || iDataSize > 9998) {
			printf("ERROR: Ugyldig data storrelse: %d\n", iDataSize);
			free(pszContent);
			return -1;
		}
		
		/* Utvid buffer med realloc - ta imot ny pakke */
		pszTemp = (char *) realloc(pszContent, iTotal + iDataSize + 1);
		if (pszTemp == NULL) {
			puts("ERROR: Reallokering feilet");
			free(pszContent);
			return -1;
		}
		pszContent = pszTemp;
		
		/* Les data fra klient */
		iBytesRead = recv(iClientSocket, pszContent + iTotal, iDataSize, 0);
		if (iBytesRead != iDataSize) {
			printf("ERROR: Fikk %d av %d bytes\n", iBytesRead, iDataSize);
			free(pszContent);
			return -1;
		}
		
		iTotal += iBytesRead;
		pszContent[iTotal] = '\0';
		printf("- Mottatt %d bytes (Total: %d)\n", iBytesRead, iTotal);
		
		/* Send bekreftelse til klient for mottatt datapakke */
		if (SendReply(iClientSocket, "250", "Data mottatt") < 0) {
			free(pszContent);
			return -1;
		}
		
		/* Sjekk sluttmarkering - carriage return + line feed */
		if (strstr(pszContent, "\r\n\r\n.\r\n") != NULL) {
			puts("- Sluttmarkering funnet (CRLF CRLF . CRLF) - Overforing avsluttet");
			break;
		}
	}
	
	/* Lagre mottatt fil til disk */
	pFile = fopen(pszFileName, "w");
	if (pFile == NULL) {
		printf("ERROR: Kunne ikke aapne %s\n", pszFileName);
		free(pszContent);
		return -1;
	}
		
	fwrite(pszContent, 1, iTotal, pFile);
	fclose(pFile);
	printf("Fil lagret: %s (%d bytes)\n", pszFileName, iTotal);
		
	/* Frigjor minne for aa unngaa minnelekkasje! */
	free(pszContent);
	pszContent = NULL;
		
	return 0;
}

/*** Haandter QUIT ****************************************************/
static int HandleQuit (int iClientSocket) {
	struct EWA_EXAM25_TASK5_PROTOCOL_CLOSECOMMAND stQuit;
	
	memset(&stQuit, 0, sizeof(stQuit));
	
	/* Les QUIT melding fra klient */
	if (recv(iClientSocket, &stQuit, sizeof(stQuit), 0) != (int) sizeof(stQuit)) {
		puts("ERROR: Kunne ikke lese QUIT");
		return -1;
	}
	
	/* Valider at kommando er QUIT */
	if (strncmp(stQuit.acCommand, "QUIT", 4) != 0) {
		printf("ERROR: QUIT er forventet, fikk: %.4s\n", stQuit.acCommand);
		return -1;
	}
	return SendReply(iClientSocket, "221", "Paa gjensyn! Server lukkes...");
}

/**********************************************************************/
/*** KLIENTSESJON *****************************************************/
/**********************************************************************/

/*** Haandter klientsesjonen ******************************************/
int HandleClient (int iClientSocket, char *pszId, int *piRun) {
	struct EWA_EXAM25_TASK5_PROTOCOL_SERVERACCEPT stAccept;
	char szFileName[MAX_FILENAME] = {0};
	char szComm[12] = {0};
	char szTemp[128] = {0};
	int iTransfer = FALSE;
	
	memset(&stAccept, 0, sizeof(stAccept));
	
	/* Send 220 server-aksept til klient naar de kobler til */
	memcpy(stAccept.stHead.acMagicNumber, "EWP", 3);
	memcpy(stAccept.stHead.acDataSize, "0064", 4);
	stAccept.stHead.acDelimeter[0] = '|';
	memcpy(stAccept.acStatusCode, "220", 3);
	stAccept.acHardSpace[0] = 0x20;
	sprintf(szTemp, "127.0.0.1 SMTP %s", pszId);
	strncpy(stAccept.acFormattedString, szTemp, 50);
	stAccept.acFormattedString[50] = '\0';
	stAccept.acHardZero[0] = '\0';
	
	if (send(iClientSocket, &stAccept, sizeof(stAccept), 0) != (int) sizeof(stAccept)) {
		puts("ERROR: Kunne ikke sende server aksept");
		return -1;
	}
	puts("- Sendt 220 server aksept");
	
	/* Loop til klient sender QUIT eller tilkobling feiler */
	while (*piRun) {
		/* Les neste kommando hvis ikke i overforingsmodus */
		if (iTransfer == FALSE) {
			if (ReadCommand(iClientSocket, szComm, sizeof(szComm)) < 0) {
				return -1;
			}
		}
	
		/* Haandter kommando basert paa hva klient sender */
		/* Sjekk overforingsmodus forst */
		if (iTransfer == TRUE) {
			if (HandleTransfer(iClientSocket, szFileName) < 0)
			return -1;
			
			iTransfer = FALSE;
			memset(szFileName, 0, sizeof(szFileName));
			
		} else if (strcmp(szComm, "HELO") == 0) {
			if (HandleHelo(iClientSocket) < 0)
			return -1;
		
		} else if (strcmp(szComm, "MAIL") == 0) {
			if (HandleMailFrom(iClientSocket) < 0)
			return -1;
		
		} else if (strcmp(szComm, "RCPT") == 0) {
			if (HandleRcptTo(iClientSocket) < 0)
			return -1;
		
		} else if (strcmp(szComm, "DATA") == 0) {
			if (HandleData(iClientSocket, szFileName, &iTransfer) < 0)
			return -1;
		
		} else if (strcmp(szComm, "QUIT") == 0) {
			/* Send 221 og sett piRun til 0 hvis klient avslutter */
			HandleQuit(iClientSocket);
			*piRun = 0;
			return 0;
		
		} else {
			/* Ukjent kommando */
			SendReply(iClientSocket, "503", "Daarlig foresporsel av kommandoer");
		}
	}
	return 0;
}

/*** SLUTT PAA FIL - protocol.c ***************************************/
