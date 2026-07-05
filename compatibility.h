#ifndef whydontihavec11 
#define whydontihavec11 
#include <string>
using namespace std;


int strint(string s) 
{
    if (s.length() == 0) 
    {
        return 0;
    }

    int res = 0;
    for (int i = 0; i < s.length(); i++) 
    {
        if (s[i] >= '0' && s[i] <= '9')
        { 
            res = res * 10 + (s[i] - '0');
        }
        
    }

    return res;

}


double stringToDouble(string s) 
{

    double res = 0, div = 1;

    bool dec = false;
    for (int i = 0; i < (int)s.length(); i++)
    {
        if (s[i] == '.') 
        {
             dec = true; 
             continue;
        }

        if (s[i] >= '0' && s[i] <= '9') 
        {
            if (dec) 
            { 
                div *= 10;
                res += (s[i] - '0') / div; 
            }
            else 
            res = res * 10 + (s[i] - '0');

        }

    }
    
    return res;
}

string intStr(int n)
{
    
    if (n == 0) 
        return "0";

    string s = "";
    while (n > 0) 
    {
        char c = (n % 10) + '0';
        s = c + s;
        n /= 10;
    }

    return s;


}


bool isDigitsOnly(string s)
{
    if (s.length() == 0) 
    {
        return false;
    }

    for (int i =0 ; i < s.length(); i++)
    {
        if (s[i] < '0' || s[i] > '9')
        {
            return false;
        }

    }

    return true;

}

#endif