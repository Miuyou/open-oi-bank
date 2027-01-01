#include <bits/stdc++.h>
using namespace std;
int cnt[200010];
map<string, int> num;
int main()
{
    int n, b, m;
    cin >> n >> b >> m;
    long long same = 0, diff = 0;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int h = 0;
        for (char c : s)
            h = (1LL * h * b + c - 'a' + 1) % m;
        int &k = num[s];
        same += k;
        diff += cnt[h] - k;
        cnt[h]++;
        k++;
    }
    cout << same << " " << diff;
}
