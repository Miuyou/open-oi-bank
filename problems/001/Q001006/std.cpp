#include <bits/stdc++.h>
using namespace std;
long long a[100005];
int main()
{
    int m, n;
    cin >> m >> n;
    long long x = 0;
    for (int j = 1; j <= n; ++j)
    {
        string op;
        cin >> op;
        if (op == "IN")
            cin >> x;
        else if (op == "OUT")
            cout << x << '\n';
        else
        {
            int i;
            cin >> i;
            if (op == "LOAD")
                x = a[i];
            if (op == "ADD")
                x += a[i];
            if (op == "SAVE")
                a[i] = x;
        }
    }
    for (int i = 1; i <= m; ++i)
        cout << a[i] << (i == m ? '\n' : ' ');
}
