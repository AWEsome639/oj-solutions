import java.util.*;
class Main{public static void main(String[] a){Scanner s=new Scanner(System.in);int n=s.nextInt(),c[]=new int[256];while(n-->0)c[s.next().charAt(0)]++;for(int i=0;i<256;i++)if(c[i]>0)System.out.println((char)i+" "+c[i]);}}
