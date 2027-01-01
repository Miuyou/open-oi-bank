#include <bits/stdc++.h>
using namespace std;
int p[200005], val[200005];

int main()
{
    int n, q, tot = 0;
    cin >> n >> q;
    while (q--)
    {
        string c;
        int x;
        cin >> c >> x;
        if (c == "cat")
        {
            if (!p[x])
                cout << "MISSING\n";
            else
                cout << val[p[x]] << '\n';
        }
        else if (c == "rm")
            p[x] = 0;
        else
        {
            int y;
            cin >> y;
            if (c == "write")
            {
                if (!p[x])
                    p[x] = ++tot;
                val[p[x]] = y;
            }
            else if (p[x] && !p[y])
            {
                if (c == "ln")
                    p[y] = p[x];
                else
                {
                    p[y] = ++tot;
                    val[p[y]] = val[p[x]];
                }
            }
        }
    }
}
