#include <bits/stdc++.h>
using namespace std;
map<int, int> a;
long long sum;
void add(int x, int y)
{
    auto it = a.lower_bound(x);
    if (it != a.end() && it->second >= y)
        return;
    if (it != a.end() && it->first == x)
    {
        sum -= it->first + it->second;
        it = a.erase(it);
    }
    while (it != a.begin())
    {
        auto p = prev(it);
        if (p->second > y)
            break;
        sum -= p->first + p->second;
        a.erase(p);
    }
    a[x] = y;
    sum += x + y;
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        add(x, y);
        printf("%zu %lld\n", a.size(), sum);
    }
}
