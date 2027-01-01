#include <bits/stdc++.h>
using namespace std;
string key[] = {"int", "double", "char", "bool", "if", "else", "for", "while", "return", "const"};
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        bool ok = true;
        for (int i = 0; i < (int)s.size(); ++i)
        {
            char c = s[i];
            if (c == '_' || ('a' <= c && c <= 'z') || ('A' <= c && c <= 'Z'))
                continue;
            if (i && '0' <= c && c <= '9')
                continue;
            ok = false;
        }
        bool word = false;
        for (int i = 0; i < 10; ++i)
            if (s == key[i])
                word = true;
        if (!ok)
            cout << "BAD\n";
        else if (word)
            cout << "KEY\n";
        else
            cout << "OK\n";
    }
}
