#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
bool st[N];
int main()
{
    long long a, b;
    int m;
    cin >> a >> b >> m;
    for (int i = 2; i <= m; ++i)
        if (!st[i])
        {
            if (a / i < b / i)
            {
                cout << i;
                return 0;
            }
            if (i <= m / i)
                for (int j = i * i; j <= m; j += i)
                    st[j] = 1;
        }
    cout << -1;
}
