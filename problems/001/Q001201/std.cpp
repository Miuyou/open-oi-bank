#include <bits/stdc++.h>
using namespace std;
struct Item
{
    int a, b;
    long long cost()
    {
        return 1LL * a * b;
    }
};
vector<Item> ver[200005];
int pos[200005];

int main()
{
    int n, q;
    cin >> n >> q;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        Item x;
        cin >> x.a >> x.b;
        ver[i].push_back(x);
        sum += x.cost();
    }
    while (q--)
    {
        char op;
        int i;
        cin >> op >> i;
        int &p = pos[i];
        sum -= ver[i][p].cost();
        if (op == 'P')
        {
            Item x;
            cin >> x.a >> x.b;
            ver[i].resize(p + 1);
            ver[i].push_back(x);
            ++p;
        }
        else if (op == 'U')
        {
            if (p > 0)
                --p;
        }
        else if (p + 1 < (int)ver[i].size())
            ++p;
        sum += ver[i][p].cost();
        cout << sum << '\n';
    }
}
