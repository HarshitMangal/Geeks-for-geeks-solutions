class Solution {
  public:
    int minTime(vector<int>& times) {
        sort(times.begin(), times.end());

                int n = times.size();
                int sum = 0;

                while (n > 3) {
                    int first = times[0];
                    int second = times[1];
                    int secondLast = times[n-2];
                    int last = times[n-1];

                    int strategy1 = first + 2*second + last;
                    int strategy2 = 2*first + secondLast + last;

                    sum += min(strategy1, strategy2);

                    n -= 2;
                }

                if (n == 3) {
                    sum += times[0] + times[1] + times[2];
                }
                else if (n == 2) {
                    sum += times[1];
                }
                else if (n == 1) {
                    sum += times[0];
                }

                return sum;
          
        
    }
};