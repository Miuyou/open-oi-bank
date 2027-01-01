#include <bits/stdc++.h>
using namespace std;
int l[200005], r[200005];

int main()
{
    int n, q;
    string s;
    cin >> n >> q >> s;
    int m = 0;
    for (int i = 0; i < n; ++i)
    {
        l[++m] = i + 1;
        if (s[i] == 'R' && i + 1 < n && s[i + 1] == 'L')
            ++i;
        r[m] = i + 1;
    }
    while (q--)
    {
        int k;
        cin >> k;
        if (k > m)
            cout << "EOF\n";
        else
            cout << l[k] << ' ' << r[k] << '\n';
    }
}
