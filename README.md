# RetiCalc-2627-ITPSUniba-G5

Dopo avere aggiunto mingw a path, gcc <file>.c -l ws2_32 -o <file>.exe per compilare.  
I comandi sotto sono partendo dalla directory iniziale della repo.  

```cd TCP/clientTCP-G5```   
```gcc client.c -l ws2_32 -o client.exe```   
```cd ../..```  
```cd TCP/serverTCP-G5```  
```gcc server.c -l ws2_32 -o server.exe```
