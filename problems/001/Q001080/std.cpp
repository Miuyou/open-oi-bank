#include <bits/stdc++.h>
using namespace std;
bool mergebit(char op, bool a, bool b)
{
    if (op == 'A')
        return a && b;
    if (op == 'O')
        return a || b;
    return a != b;
}
int main()
{
    int n, b;
    cin >> n >> b;
    int f[2] = {};
    while (n--)
    {
        char op;
        int x;
        cin >> op >> x;
        int g[2] = {};
        for (int i = 0; i < 2; ++i)
            g[mergebit(op, i, x)] += f[i];
        ++g[mergebit(op, b, !x)];
        b = mergebit(op, b, x);
        f[0] = g[0];
        f[1] = g[1];
    }
    cout << f[1];
}
