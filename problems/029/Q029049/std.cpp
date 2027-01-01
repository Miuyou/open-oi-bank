#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Block
{
    int len;
    bool array, live;
} a[N];
int main()
{
    int n, id[2] = {}, cnt = 0;
    long long sum = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        char op, u;
        cin >> op;
        if (op == 'E')
            break;
        cin >> u;
        int t = u == 'q';
        if (op == 'N' || op == 'A')
        {
            int k = 1;
            if (op == 'A')
                cin >> k;
            a[i] = {k, op == 'A', true};
            id[t] = i;
            ++cnt;
            sum += k;
            continue;
        }
        if (op == 'C')
        {
            char v;
            cin >> v;
            id[t] = id[v == 'q'];
            continue;
        }
        int b = id[t];
        if (!b)
        {
            if (op == 'R')
            {
                cout << "NULL " << i << " 0\n";
                return 0;
            }
            continue;
        }
        if (!a[b].live)
        {
            cout << (op == 'R' ? "AFTER " : "DOUBLE ") << i << " " << b << "\n";
            return 0;
        }
        if (op == 'R')
            continue;
        if (a[b].array != (op == 'B'))
        {
            cout << "TYPE " << i << " " << b << "\n";
            return 0;
        }
        a[b].live = false;
        --cnt;
        sum -= a[b].len;
    }
    if (cnt)
        cout << "LEAK " << cnt << " " << sum << "\n";
    else
        cout << "OK\n";
}
