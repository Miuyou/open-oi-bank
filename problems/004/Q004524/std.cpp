#include <bits/stdc++.h>
using namespace std;
char a[200005], b[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    while (q--)
    {
        int i;
        char t, u;
        cin >> i >> t >> u;
        bool normal = t == 'M' && a[i] != '-';
        char x = normal ? a[i] : b[i];
        if (x == '-')
            cout << "NONE\n";
        else if (x == 'H' && u == 'O')
            cout << "DENIED\n";
        else
            cout << (normal ? 'M' : 'C') << '\n';
    }
}
