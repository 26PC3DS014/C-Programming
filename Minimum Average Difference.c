
int minimumAverageDifference(int* nums, int numsSize) {
    long long total = 0;
    long long leftSum = 0;
    long long minDiff = 9223372036854775807LL;
    int result = 0;

    for (int i = 0; i < numsSize; i++) {
        total += nums[i];
    }

    for (int i = 0; i < numsSize; i++) {
        leftSum += nums[i];
        total -= nums[i];

        long long leftAvg = leftSum / (i + 1);
        long long rightAvg = 0;

        if (i != numsSize - 1) {
            rightAvg = total / (numsSize - i - 1);
        }

        long long diff = leftAvg - rightAvg;

        if (diff < 0) {
            diff = -diff;
        }

        if (diff < minDiff) {
            minDiff = diff;
            result = i;
        }
    }

    return result;
}



input :nums = [2,5,3,9,5,3]



output:3