#include <bits/stdc++.h>
using namespace std;
int row[200005], delta[200005];
bool stop[200005];

int main()
{
    int n, q;
    long long v;
    cin >> n >> q >> v;
    for (int i = 1; i <= n; ++i)
        cin >> row[i] >> delta[i];
    int p = 1;
    while (q--)
    {
        char c;
        cin >> c;
        if (c == 'B')
        {
            int x;
            cin >> x;
            stop[x] = !stop[x];
        }
        if (c == 'P')
            cout << row[p] << ' ' << v << '\n';
        if ((c == 'S' || c == 'C') && p <= n)
        {
            v += delta[p++];
            if (c == 'C')
            {
                while (p <= n && !stop[row[p]])
                    v += delta[p++];
            }
        }
    }
}
