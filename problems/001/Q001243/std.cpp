#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int cnt = 0;
    for (char c : s)
    {
        if (c >= 'A' && c <= 'Z')
            c = c - 'A' + 'a';
        if (c < 'a' || c > 'z')
            continue;
        if (cnt % 2 == 0)
            c = c - 'a' + 'A';
        cout << c;
        cnt++;
    }
    if (!cnt)
        cout << "-";
}
