#include <bits/stdc++.h>
using namespace std;
struct node
{
    vector<int> a;
    int p = 0;
    long long sum = 0;
};
int main()
{
    int n;
    cin >> n;
    map<int, node> b;
    vector<int> order;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        int x;
        cin >> c >> x;
        if (!b.count(x))
            order.push_back(x);
        auto &t = b[x];
        if (c == 'A')
            t.a.push_back(i);
        else if (t.p < (int)t.a.size())
        {
            t.sum += i - t.a[t.p];
            t.p++;
        }
    }
    cout << order.size() << "\n";
    for (int x : order)
    {
        auto &t = b[x];
        printf("%d %d %lld\n", x, (int)t.a.size() - t.p, t.sum);
    }
}
