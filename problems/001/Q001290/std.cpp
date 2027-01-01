#include <bits/stdc++.h>
using namespace std;
int main()
{
    string p, s;
    cin >> p;
    getline(cin, s);
    getline(cin, s);
    for (char &c : p)
        c = tolower(c);
    for (char &c : s)
        c = tolower(c);
    int n = s.size(), m = p.size(), a = 0, b = 0, pos = 0;
    for (int i = 0; i < n;)
    {
        if (s[i] == ' ')
        {
            i++;
            continue;
        }
        int l = i;
        while (i < n && s[i] != ' ')
            i++;
        if (i - l >= m && s.compare(l, m, p) == 0)
        {
            b++;
            if (i - l == m)
            {
                a++;
                if (!pos)
                    pos = l + 1;
            }
        }
    }
    cout << a << " " << b << " " << pos;
}
