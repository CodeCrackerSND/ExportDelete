#define WIN32_LEAN_AND_MEAN
#define WIN32_DEFAULT_LIBS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LINE_LENGTH 10024

int is_printable(char ch)
{
    if (ch >= 32 && ch <= 126)  // Check if the character is within printable range
	return 1;

	if (ch=='\n'||ch=='\r') return 1; // if is newline return 1

	if (ch==0) return 0; // if is NULL return 0

	return 0;  // char not printable
}

// Custom getline function
char* getline_custom(FILE* fp, char* linei)
{
    int ch;
    int len = 0;
	if (linei==NULL)
    linei = (char*)malloc(MAX_LINE_LENGTH);

    if (!linei)
        return NULL; // Memory allocation failed

	linei[0] = 0;

    while ((ch = fgetc(fp)) != EOF && ch != '\n')
	{
        // Ensure we don't overflow the buffer
        if (len < MAX_LINE_LENGTH - 1 && is_printable(ch))
            linei[len++] = (char)ch;
    }

    // Null-terminate the string
    linei[len] = '\0';

    if (ch == EOF && len == 0)
	{
        free(linei);
        return NULL; // No data was read
    }

    return linei;
}

char NewFileName[25000];
char *get_filename(const char *filename) {
	strcpy(NewFileName, filename);
	int len = strlen(NewFileName);
	for (int i=len-1;i>=0;i--)
{
	if (NewFileName[i]=='.')
	{
		NewFileName[i] = 0;  // mark the end of string
			break;
	}
}

	return NewFileName;
}

char* GetParameter(char* pChar)
{

	if (*pChar == '"')
	{
		pChar++;
		while (*pChar && *pChar != '"')
			pChar++;

	}
	else
	{
		while (*pChar && *pChar != ' ')
			pChar++;
	}

	while (*pChar&&*pChar==' ')
		pChar++;
	
	return pChar;
}

// Function to convert a string to lowercase
void to_lowercase(char *str)
{
    for (int i = 0; str[i]; i++)
        str[i] = tolower((unsigned char)str[i]);
}

// Function to find the index of str2 in str1 starting from offset (case-insensitive)
int find_index_with_offset_case_insensitive(const char *str1, const char *str2, size_t offset) {
    // If the offset is beyond the length of the string, return -1 (not found)
    if (offset >= strlen(str1))
        return -1;
    
    // Create copies of the strings and convert them to lowercase
    char str1_copy[strlen(str1) + 1]; // +1 for the null terminator
    char str2_copy[strlen(str2) + 1];
    strcpy(str1_copy, str1);
    strcpy(str2_copy, str2);

    to_lowercase(str1_copy);
    to_lowercase(str2_copy);

    // Start searching from the offset position in the lowercase strings
    const char *start_pos = str1_copy + offset;

    // Use strstr to find the substring from the offset position (case-insensitive)
    const char *found_pos = strstr(start_pos, str2_copy);

    if (found_pos != NULL) // Return the index relative to the original string
        return found_pos - str1_copy; // Difference between the start position and the found position
    

    return -1;  // Return -1 if the substring is not found
}

/*
unsigned int min_of_three(unsigned int a, unsigned int b, unsigned int c) {
    unsigned int min_val = a;  // Assume a is the smallest

    if (b < min_val)
        min_val = b;  // If b is smaller than current min, update min_val
    
    if (c < min_val)
        min_val = c;  // If c is smaller than current min, update min_val
    
    return min_val;
}
*/

unsigned int min_of_two(unsigned int a, unsigned int b)
{
    if (a < b)
        return a;
     else
        return b;
}

unsigned int GetTwoStringsOffset(char* str, char* tobe1, char* tobe2, size_t offset)
{
int offset1 = find_index_with_offset_case_insensitive(str, tobe1, offset);
int offset2 = find_index_with_offset_case_insensitive(str, tobe2, offset);
return min_of_two(offset1, offset2);
}

char* RemoveComma(char* pChar)
{

	while (*pChar == ' ')
	pChar++;

	if (*pChar == '"')
	{
		pChar++;

		char* pEnd = pChar;

		while (*pEnd && *pEnd != '"')
			pEnd++;

		if (*pEnd=='"')
			*pEnd=0;

	}
	return pChar;
}


int file_exists(const char *filename)
{
    // Try to open the file in read mode
    FILE *file = fopen(filename, "r");
    
    if (file)
	{
        // File exists, so close the file and return true
        fclose(file);
        return 1;  // File exists
    }
    
    // If fopen() fails, the file does not exist or cannot be opened
    return 0;  // File does not exist
}

int strcmpi_n(char* a, char* b)
{
	int len = strlen(b);
    for (int i = 0; i < len; i++)
    {
        if (tolower(a[i])!=tolower(b[i]))
			return -1;
    }

	return 0; // strins are equal
}

char* SkippQuote(char* str)
{
	while (str[0]!=0&&str[0]=='"')
			str++;
	return str;
}

char *inputfile;
int BOnlyValue = 0;
void ParseParameters(void)
{
	BOnlyValue = 0;
	char *pChar;
	inputfile = NULL;
	pChar = GetCommandLine();

	//strcpy(pChar, "ExportDelete.exe NeroPortable.reg -OnlyValue");
	//strcpy(pChar, "D:\\ProjectNew\\Native\\ExportDelete\\ExportDelete.exe \"D:\\ProjectNew\\Native\\ExportDelete\\NeroPortable.reg\" -OnlyValue");
	//strcpy(pChar, "D:\\ProjectNew\\Native\\ExportDelete\\ExportDelete.exe NeroPortable.reg -OnlyValue -aa");

	if (pChar==NULL)
	{
	printf("No command line, WTF is going on!\n");
	ExitProcess(0);
	}
	else
	{
	printf("Command line is: \r\n");
	printf("%s\r\n", pChar);
	}

	char* SecondParameter = GetParameter(pChar);
	char* ThirdParameter = NULL;
	char* FourParameter = NULL;
	char* FiveParameter = NULL;

	if (SecondParameter!=NULL)
	ThirdParameter = GetParameter(SkippQuote(SecondParameter));

	if (ThirdParameter!=NULL)
	FourParameter = GetParameter(SkippQuote(ThirdParameter));

	if (FourParameter !=NULL)
	FiveParameter = GetParameter(SkippQuote(FourParameter));
	
	if (SecondParameter!=NULL)
	SecondParameter = RemoveComma(SecondParameter);

	if (ThirdParameter!=NULL)
	ThirdParameter = RemoveComma(ThirdParameter);

	if (FourParameter!=NULL)
	FourParameter = RemoveComma(FourParameter);

	if (FiveParameter!=NULL)
	FiveParameter = RemoveComma(FiveParameter);

 	if (SecondParameter!=NULL&&file_exists(SecondParameter))
		inputfile = SecondParameter;
 	else if (ThirdParameter!=NULL&&file_exists(ThirdParameter))
		inputfile = ThirdParameter;
 	else if (FourParameter!=NULL&&file_exists(FourParameter))
		inputfile = FourParameter;
 	else if (FiveParameter!=NULL&&file_exists(FiveParameter))
		inputfile = FiveParameter;

 	if (SecondParameter!=NULL&&strcmpi_n(SecondParameter,"-OnlyValue")==0)
		BOnlyValue = 1;
 	else if (ThirdParameter!=NULL&&strcmpi_n(ThirdParameter,"-OnlyValue")==0)
		BOnlyValue = 1;
 	else if (FourParameter!=NULL&&strcmpi_n(FourParameter,"-OnlyValue")==0)
		BOnlyValue = 1;
 	else if (FiveParameter!=NULL&&strcmpi_n(FourParameter,"-OnlyValue")==0)
		BOnlyValue = 1;

	if (inputfile==NULL||inputfile[0]==0)
	{
	int Offset2 = 0;
	int FirstFilePath = 0;
	int currentOffset = GetTwoStringsOffset(pChar, "-OnlyValue", ":\\", 0);
	if (currentOffset<0)
	{
		
	}
	else if (currentOffset<=2)  // we have some at begining
	{
	int PossibleFilePath1 = currentOffset;
	while (pChar[PossibleFilePath1]!=' ')
			PossibleFilePath1++;
	
	PossibleFilePath1++;
	char* RightFilePath1 = pChar+PossibleFilePath1;
	
	Offset2 = currentOffset+2;
	FirstFilePath = GetTwoStringsOffset(pChar, "-OnlyValue", ":\\", Offset2);

	while (pChar[FirstFilePath]!=' ')
			FirstFilePath--;
	
	FirstFilePath++;

	char* RightFilePath = pChar+FirstFilePath;
	char* isSpace = RightFilePath-1;
	if (isSpace[0]==' ')
	{
		isSpace[0] = 0;  // mark the end of string
		RightFilePath1 = RemoveComma(RightFilePath1);
 		if (RightFilePath1!=NULL&&file_exists(RightFilePath1))
		inputfile = RightFilePath1;
		else if (RightFilePath!=NULL&&file_exists(RightFilePath))
		inputfile = RightFilePath;
		else
		isSpace[0]=' ';  // restore string

 		if (RightFilePath1!=NULL&&strcmpi_n(RightFilePath1,"-OnlyValue")==0)
			BOnlyValue = 1;
 		else if (RightFilePath!=NULL&&strcmpi_n(RightFilePath,"-OnlyValue")==0)
			BOnlyValue = 1;

 		if (inputfile!=NULL&&file_exists(inputfile))
		return;

	}
	
	
	unsigned int offsetEnd = GetTwoStringsOffset(pChar, "-OnlyValue", ":\\", FirstFilePath+2);
	if (offsetEnd==-1)
	{
	RightFilePath = RemoveComma(RightFilePath);
 	if (RightFilePath!=NULL&&file_exists(RightFilePath))
		inputfile = RightFilePath;

	if (RightFilePath[strlen(RightFilePath)-1]==' ')
	{
		RightFilePath[strlen(RightFilePath)-1]=0;
 		if (RightFilePath!=NULL&&file_exists(RightFilePath))
			inputfile = RightFilePath;
	}

	}
	else
	{

		while (pChar[offsetEnd]!=' '&&pChar[offsetEnd]!=0)
		offsetEnd--;

		pChar[offsetEnd] = 0; // mark the end of string

		RightFilePath = RemoveComma(RightFilePath);

 		if (RightFilePath!=NULL&&file_exists(RightFilePath))
			inputfile = RightFilePath;

		char* PossibleOptionString = pChar+strlen(pChar)+1;

 		if (PossibleOptionString!=NULL&&strcmpi_n(PossibleOptionString,"-OnlyValue")==0)
		BOnlyValue = 1;
		else
		{
		unsigned int offsetStartOption = GetTwoStringsOffset(PossibleOptionString, "-OnlyValue", ":\\", 0);

		while (pChar[offsetStartOption]!=' '&&pChar[offsetStartOption]!=0)
			offsetStartOption--;
	
		offsetStartOption++;

		char* OptionStart = pChar+offsetStartOption;
		}

	}
	}
	else
	{
	// we don't have something at small offset
	int offsetNext = 0;
	int offsetexe = find_index_with_offset_case_insensitive(pChar, ".exe", 0);
	if (offsetexe>2)
	{
			offsetNext = offsetexe;
			while (pChar[offsetNext]!=' '&&pChar[offsetNext]!=0)  // find the next space
			offsetNext++;

			offsetNext++;
			char* ParamExe = pChar+offsetNext;

			if (ParamExe!=NULL)
			ParamExe = RemoveComma(ParamExe);

			if (ParamExe!=NULL&&file_exists(ParamExe))
				inputfile = ParamExe;

			unsigned int offsetEnd = GetTwoStringsOffset(ParamExe, "-OnlyValue", ":\\", 0);
			
			if (offsetEnd==-1)
			{
			ParamExe = RemoveComma(ParamExe);
 			if (ParamExe!=NULL&&file_exists(ParamExe))
				inputfile = ParamExe;

			if (ParamExe[strlen(ParamExe)-1]==' ')
			{
			ParamExe[strlen(ParamExe)-1]=0;
 				if (ParamExe!=NULL&&file_exists(ParamExe))
					inputfile = ParamExe;
			}
			
			}
			else if (offsetEnd<=2)  // we have some at begining
			{
			unsigned int offset2End = GetTwoStringsOffset(ParamExe+offsetEnd+1, "-OnlyValue", ":\\", 0);
			int Replaced = -1;
			int Offset3End = offsetEnd+1+offset2End;
			if (Offset3End>0)
			{
			char* NextParameter = ParamExe+Offset3End;
 			if (NextParameter!=NULL&&strcmpi_n(NextParameter,"-OnlyValue")==0)
				BOnlyValue = 1;
			}

			if (ParamExe[Offset3End-1]==' ')
			{
			Replaced = Offset3End-1;
			ParamExe[Replaced]=0; // mark the end of string
			}
			
 			if (ParamExe!=NULL&&file_exists(ParamExe))
				inputfile = ParamExe;
			else
			{
			ParamExe = RemoveComma(ParamExe);
 			if (ParamExe!=NULL&&file_exists(ParamExe))
				inputfile = ParamExe;
			}

			}
			else  // if we have next offset
			{
			char* Nextparameter2 = ParamExe+offsetEnd;

			int Replaced = -1;
			if (ParamExe[offsetEnd-1]==' ')
			{
			Replaced = offsetEnd-1;
			ParamExe[Replaced]=0; // mark the end of string
			}

 			if (Nextparameter2!=NULL&&strcmpi_n(Nextparameter2,"-OnlyValue")==0)
				BOnlyValue = 1;

 			if (ParamExe!=NULL&&file_exists(ParamExe))
				inputfile = ParamExe;

			}
	}

	}
    }
}

int __cdecl main(void)
{

	ParseParameters();

	if (inputfile==NULL||inputfile[0]==0||!file_exists(inputfile))
	{
	printf("Please specify a reg file!\n");
	printf("Usage: ExportDelete input.regfile -OnlyValue\n");
	printf("-OnlyValue parameter will export reg delete only if registry has registry key value\n");
	printf("Example: ExportDelete registryimport.reg -OnlyValue\n");
	printf("The output file will be automatically generated in _delete.reg file\n");
	}
	else
	{
		if (BOnlyValue==1)
			printf("Exporting only registry which have a value!\r\n");
		else
			printf("Exporting all registry!\r\n");

	FILE *fpri;
    if ((fpri = fopen(inputfile,"r"))!=NULL)
        {

	char *line = NULL;
	char *NextLine = NULL;
	char lastLine[500];
	char* outfile = get_filename(inputfile);
	strcat(outfile, "_delete.reg");
 	printf("Out file:");
 	printf(outfile);
 	printf("\n");

    //open file sample.txt in write mode 
    FILE *fptwo = fopen(outfile, "w"); 
    if (fptwo == NULL)
	{
	printf("Can't open for write out file\n");
	ExitProcess(0);
	}
	int FirstLineWrote = 0;

    while ((line = getline_custom(fpri,line)) != NULL)
	{
		if (line==0) continue;

		if (FirstLineWrote==0&&line!=NULL&&line[0]!=0)
		{
		if (line[strlen(line)-1] != '\n')  // if strings doesn't end with newline
			strcat(line, "\r\n");
        fprintf(fptwo,"%s", line);  // write first reg line
		FirstLineWrote = 1;
		}
		else if  (line!=0&&line[0]=='['&&line[strlen(line)-2]==']'&&(lastLine==0||strcmp(line,lastLine)!=0))
		{
		strcpy(lastLine, line); // used for checking for duplicates

		if (BOnlyValue==1)
		{
		// Save the current position of the file pointer
    	long saved_position = ftell(fpri);

		if ((NextLine = getline_custom(fpri,NextLine))!= NULL)
		{
		if (NextLine[0]!='"'&&NextLine[0]!='@')  // skipp if doesn't start with " or @ which means value
			continue;  // @="AdvrCntr6.dll"

		if (strstr(NextLine, "\"=")==NULL&&strstr(NextLine, "=\"")==NULL)
			continue;

		}

		// Restore the file pointer to the saved position
    	fseek(fpri, saved_position, SEEK_SET);  // SEEK_SET sets the position relative to the start of the file

		}

		if (line[1]!='-')  // if isn't already registry remove add '-'
		{
		memmove(line+1, line, strlen(line)-1);
		line[1]='-';
		}
        fprintf(fptwo,"%s\n", line);

		}

    }

			if (line!=NULL)
			free(line);

			if (NextLine!=NULL)
			free(NextLine);

			fclose(fptwo);
            fclose(fpri);
        }
    else
        {
		printf("Specified reg file doesn't exist!\n");
		printf("%s",inputfile);
        }


	}
	ExitProcess(0);
}
