            void d(int e,int f){for(int i=0;i<=e;i++){printf                        ("\033[%d;%dH",0,i);printf("─"                  
           );printf("\033[%d;%dH",f,i);printf("─");}for(int i                     =0;i<=f;i++){printf("\033[%d;%dH",i,0);printf     
           ("│");printf("\033[%d;%dH",i,e);printf("│");}printf                  ("\033[%d;%dH",0,0);printf("┌");printf("\033[%d;%dH"
                                ,0,e);printf("┐")  ;printf("\033[%d;%dH"       ,f,0);printf                      ("└");printf("\033[%d;%dH"
                                    ,f,e);printf(  "┘");}char*               a[]={" ","⢘"                            ,"⣛","⠟","⠿",  
         "⢿","⣿","⣿",                "⣿","⡆"," ","⢠","⣾","⡿","⣛"           ,"⡟","⠻","⢿"    ,"⣶","⣄"," "               ,"⣿","⣿"," ", 
         " ","⣸","⣿"                  ,"⠇","⢿","⣿"   ,"⣰","⣿","⠋"         ,"⣸","⣿","⠃"    ," ","⢀","⣿"                 ,"⡿","⠰","⠿" 
        ,"⠷","⠶","⠿"                  ,"⠛","⠉"," "    ,"⠘","⣿","⡟"      ,"⠁"," ","⠿"      ,"⠿","⠾","⠾"                 ,"⠟","⠋"," " 
        ," ","⣀","⣀"                  ,"⣄","⣤","⣤"    ,"⣤","⣤","⣤"     ,"⣭","⣤","⣤"      ,"⣤","⣤","⣤"                  ,"⣠","⣀","⡀" 
       ," "," ","⠛"                  ,"⠻","⠿","⠿"      ,"⡿","⣿","⣿"  ,"⣥","⣤","⣤"        ,"⣤","⣿","⣿"                 ,"⡿","⡿","⠿"  
       ,"⠿","⠟","⠋"                 ," "};int b         =5,c=20;volatile int g          =0;void h(int                ){g=1;}volatile
      int k=1;void                 u(int){k=1;          }int main(){struct sigaction     l;sigemptyset             (&l.sa_mask)     
      ;l.sa_flags=            0;l.sa_handler             =h;sigaction(SIGINT           ,&l,NULL);struct         sigaction m;        
     sigemptyset(&m.sa_mask);m.sa_flags=                  0;m.sa_handler=              u;sigaction(SIGWINCH,&m,NULL);int e          
     =-1,f=-1;int x=2,y=2;int o=2,p=                      2;int dx=1,dy               =3;int q=0;printf("\033[?25l");               
    printf("\033[2J");fflush                               (stdout);while             (!g){if(k){printf("\033[2J"                   
                                                            );struct                                                                
                                                             winsize                                                                
                                                             r;ioctl                                                                
                                                                                                                                        
                           (STDOUT_FILENO,TIOCGWINSZ,&r);e=r.ws_col;f=r.ws_row;e=e-(e+c)%abs(dy);f                                  
            =f-(f+b)%abs(dx);d(e,f);k=0;}for(int i=0;i<b;i++){printf("\033[%d;%dH",o+i,p);for(int j=0;j<c;j++){printf               
    (" ");}fflush(stdout);}printf("\033[%dm",91                          +q%7);for(int i=0;i<b;i++){printf("\033[%d;%dH"            
 ,x+i,y);for(int j=0;j<c;j++){printf("%s",a[i                              *c+j]);}}printf("\033[0m");fflush(stdout);int s=x        
   +dx,t=y+dy;if(!(1<(s+0)&&(s+b-1)<f)){dx*=-1                            ;q++;}if(!(1<(t+0)&&(t+c-1)<e)){dy*=-1;q++;}o=x           
           ;p=y;x+=dx;y+=dy;usleep(200*1000);}printf(              "\033[?25h");printf("\033[2J");fflush(stdout);return             
                        0;}/*gcc dvd.c -o dvd -include signal.h -include stdio.h -include sys/ioctl.h \
                                     -include stdlib.h -include unistd.h*/
                                     