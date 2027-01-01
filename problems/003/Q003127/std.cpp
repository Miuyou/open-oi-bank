#include <bits/stdc++.h>
using namespace std;
map<vector<int>, int> first;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int m;
        scanf("%d", &m);
        vector<int> a(m);
        for (int &x : a)
            scanf("%d", &x);
        vector<int> v = a;
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        for (int &x : a)
            x = lower_bound(v.begin(), v.end(), x) - v.begin() + 1;
        auto it = first.emplace(a, i).first;
        printf("%d\n", it->second);
    }
}
