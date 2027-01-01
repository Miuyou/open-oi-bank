#include <bits/stdc++.h>
using namespace std;
int c[26];
int choose(int m, int last, int low)
{
    int x = -1, must = -1;
    for (int i = 0; i < 26; ++i)
    {
        if (c[i] > (m + (i != last)) / 2)
            return -1;
        if (c[i] > m / 2)
            must = i;
        if (i != last && i > low && c[i] && x < 0)
            x = i;
    }
    if (must != -1)
        return must > low ? must : -1;
    return x;
}
int main()
{
    string s;
    cin >> s;
    int n = s.size(), pos = n - 1;
    for (int i = 1; i < n; ++i)
        if (s[i] == s[i - 1])
        {
            pos = i;
            break;
        }
    for (int i = pos + 1; i < n; ++i)
        ++c[s[i] - 'a'];
    for (int i = pos; i >= 0; --i)
    {
        int a = s[i] - 'a';
        ++c[a];
        int t = choose(n - i, i ? s[i - 1] - 'a' : -1, a);
        if (t < 0)
            continue;
        for (int j = i; j < n; ++j)
        {
            if (j != i)
                t = choose(n - j, t, -1);
            s[j] = 'a' + t;
            --c[t];
        }
        cout << s << "\n";
        return 0;
    }
    cout << "NONE\n";
}
