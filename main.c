#include<stdio.h>
#include<stdlib.h>
#include<mysql.h>

MYSQL *conn;

void connectDB(){
    conn = mysql_init(NULL);

    if(conn == NULL){
        printf("mysql initialzation failed");
        exit(1);
    }

    if(mysql_real_connect(conn,"localhost","collegeuser","collage123","college",3306,NULL,0)==NULL){
        printf("database coonection failed: %s\n",mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    printf("connected to college databse");

}

void clearInput() {
    int c = getchar();
      while (c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size) {
    fgets(str, size, stdin);
    int i = 0;
    while(str[i] != '\0' && str[i] != '\n')
        i++;
    if(str[i] == '\n') 
        str[i] = '\0';
    else
        clearInput();

}




int main(){

    connectDB();

    return 0;
}