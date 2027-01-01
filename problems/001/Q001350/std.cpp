#include <bits/stdc++.h>
using namespace std;
string src[200005], dst[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 0; i <= n; ++i)
    {
        cin >> src[i];
        if (src[i] == "-")
            src[i].clear();
    }
    int in = 0, out = 0, p = 0;
    while (q--)
    {
        char c;
        cin >> c;
        if (c == 'I')
        {
            cin >> in;
            p = 0;
        }
        else if (c == 'C')
        {
            if (p < (int)src[in].size())
                dst[out] += src[in][p++];
        }
        else
        {
            cin >> out;
            if (c == 'W')
                dst[out].clear();
        }
    }
    for (int i = 0; i <= n; ++i)
    {
        if (dst[i].empty())
            cout << "-\n";
        else
            cout << dst[i] << '\n';
    }
}
