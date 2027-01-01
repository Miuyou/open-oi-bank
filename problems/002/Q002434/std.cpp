#include <bits/stdc++.h>
using namespace std;
int cnt[200005], state[200005];

int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> cnt[i];
        state[i] = -1;
    }
    int all = 0, err = 0;
    while (m--)
    {
        string op;
        cin >> op;
        if (op == "one")
        {
            int i;
            cin >> i >> state[i];
        }
        else if (op == "all")
            cin >> all;
        else
            cin >> err;
    }
    long long total = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (state[i] == 1 || (state[i] == -1 && all))
            total += cnt[i];
    }
    if (err)
        cout << 0 << ' ' << total;
    else
        cout << total << ' ' << 0;
}
