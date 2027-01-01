#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int h[N];
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    for (int i = 0; i < n; ++i)
        h[i + 1] = h[i] + (s[i] == 'x') - (s[i] == 'A');
    int need = h[n] - 1;
    for (int i = n - 1; i >= 1; --i)
        h[i] = min(h[i], h[i + 1]);
    if (h[1] < 1)
    {
        cout << -1;
        return 0;
    }
    int d = 0;
    for (int i = 0; i < n; ++i)
    {
        if (s[i] != '?')
            continue;
        if (d < need && h[i + 1] >= d + 2)
        {
            s[i] = 'A';
            d++;
        }
        else
            s[i] = 'B';
    }
    if (d == need)
        cout << s;
    else
        cout << -1;
}
