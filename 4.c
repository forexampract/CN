#include <stdio.h>
#include <string.h>

int main(){

char data[100], key[100], temp[100];
int i, j, n, k ,error = 0;

printf("Enter Data:");
scanf("%s", data);

printf("Enter key:");
scanf("%s", key);

n = strlen(data);
k = strlen(key);

strcpy (temp, data);

for(i=0; i < k-1; i++)
    strcat(temp, "0");

    for(i=0; i <= strlen(temp) - k; i++)
{
    if(temp[i] == '1')
    {
        for(j=0; j < k; j++)
        {
            if(temp[i+j] == key[j])
                temp[i+j] = '0';
            else
                temp[i+j] = '1';
        }
    }
}

printf("\nCRC:");
for(i=n; i<strlen(temp); i++)
printf("%c", temp[i]);

printf("\n\ntransmitted data = %s", data);
for(i=n; i<=strlen(temp); i++)
printf("%c", temp[i]);

printf("\n\n\nEnter Received data:");
scanf("%s", temp);

    for(i=0; i <= strlen(temp) - k; i++)
{
    if(temp[i] == '1')
    {
        for(j=0; j < k; j++)
        {
            if(temp[i+j] == key[j])
                temp[i+j] = '0';
            else
                temp[i+j] = '1';
        }
    }
}

for(i=strlen(temp)-k+1; i<strlen(temp); i++)
{
    if(temp[i] == '1')
    {
        error = 1;
        break;
    }
}

if(error)
    printf("error detected\n");
else
    printf("No erroe detected\n");


return 0;

}


