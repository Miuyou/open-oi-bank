#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 5;
string s[N];
int reads;
void distribute(const vector<int> &a, int p)
{
    if (a.size() == 1)
    {
        cout << a[0] << " " << reads << "\n";
        return;
    }
    vector<int> bucket[11];
    for (int i : a)
    {
        int b = 0;
        if (p < int(s[i].size()))
            b = s[i][p] - '0' + 1;
        bucket[b].push_back(i);
        ++reads;
    }
    for (int i : bucket[0])
        cout << i << " " << reads << "\n";
    for (int b = 1; b <= 10; ++b)
        if (!bucket[b].empty())
            distribute(bucket[b], p + 1);
}
int main()
{
    int n;
    cin >> n;
    vector<int> a;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        a.push_back(i);
    }
    distribute(a, 0);
}
