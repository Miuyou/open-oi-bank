#include <bits/stdc++.h>
using namespace std;
bool written[105];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        char op;
        int x;
        cin >> op >> x;
        if (op == 'W')
        {
            int v;
            cin >> v;
            written[x] = true;
        }
        else if (op == 'C')
            written[x] = false;
        else
        {
            int r;
            cin >> r;
            int d = x <= r ? 1 : -1;
            for (int j = x;; j += d)
            {
                if (!written[j])
                {
                    cout << i << ' ' << j << '\n';
                    return 0;
                }
                if (j == r)
                    break;
            }
        }
    }
    cout << "0 0\n";
}
