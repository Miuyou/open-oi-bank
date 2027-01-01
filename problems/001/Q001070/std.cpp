#include <bits/stdc++.h>
using namespace std;
char kind[200005];
int main()
{
    int m, n;
    cin >> m >> n;
    for (int i = 1; i <= n; ++i)
    {
        char op;
        int x, v;
        cin >> op >> x >> v;
        if (op == 'W')
        {
            if (kind[x] != 'V')
            {
                cout << i;
                return 0;
            }
        }
        else
        {
            if (kind[x])
            {
                cout << i;
                return 0;
            }
            kind[x] = op;
        }
    }
    cout << 0;
}
