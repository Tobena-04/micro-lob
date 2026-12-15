runs=10
for ((i = 1; i <= runs; i++)); do
    ./build/micro_lob
done | awk -F':' '
{
    label = $1
    sub(/[[:space:]]+$/, "", label)
    val = $2
    sub(/^[[:space:]]+/, "", val)

    if (label == "Best bid" || label == "Best ask") {
        split(val, parts, /[[:space:]]*x[[:space:]]*/)
        px_sum[label] += parts[1]
        qty_sum[label] += parts[2]
        cnt[label]++
    } else if (val ~ /^[0-9.eE+-]+$/) {
        if (!(label in seen)) {
            seen[label] = 1
            order[++n] = label
        }
        sum[label] += val
        cnt[label]++
    }
}
END {
    print "=== MicroLOB Benchmark (avg over " cnt["Orders requested"] " runs) ==="
    for (i = 1; i <= n; i++) {
        k = order[i]
        avg = sum[k] / cnt[k]
        if (k == "Throughput (o/s)") {
            printf "%-17s: %.5e\n", k, avg
        } else if (k == "Total time (ms)" || k == "Avg latency (ns)") {
            printf "%-17s: %.3f\n", k, avg
        } else {
            printf "%-17s: %.2f\n", k, avg
        }
    }
    if (cnt["Best bid"]) {
        printf "%-17s: %.2f x %.2f\n", "Best bid", px_sum["Best bid"] / cnt["Best bid"], qty_sum["Best bid"] / cnt["Best bid"]
    }
    if (cnt["Best ask"]) {
        printf "%-17s: %.2f x %.2f\n", "Best ask", px_sum["Best ask"] / cnt["Best ask"], qty_sum["Best ask"] / cnt["Best ask"]
    }
}'
