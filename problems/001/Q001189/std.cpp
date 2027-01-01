#include <bits/stdc++.h>
using namespace std;
vector<long long> a[200005];
int st[200005], top;

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a[i].push_back(x);
    }
    while (q--)
    {
        string op;
        cin >> op;
        if (op == "OUT")
        {
            a[st[top]].pop_back();
            --top;
        }
        else
        {
            int i, x;
            cin >> i >> x;
            if (op == "IN")
            {
                st[++top] = i;
                a[i].push_back(x);
            }
            else
            {
                a[i].back() += x;
                cout << a[i].back() << '\n';
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << a[i].back() << ' ';
}
