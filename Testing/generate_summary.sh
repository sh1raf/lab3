#!/bin/bash

REPORTS_DIR=$1

echo "<!DOCTYPE html>"
echo "<html>"
echo "<head>"
echo "    <title>Test Results Summary</title>"
echo "    <style>"
echo "        body { font-family: Arial, sans-serif; margin: 20px; }"
echo "        .summary { background: #f5f5f5; padding: 15px; border-radius: 5px; }"
echo "        .test { margin: 10px 0; padding: 10px; border-left: 4px solid #ccc; }"
echo "        .passed { border-color: #4CAF50; background: #e8f5e8; }"
echo "        .failed { border-color: #f44336; background: #ffeaea; }"
echo "        .report-link { margin-left: 10px; }"
echo "        h1 { color: #333; }"
echo "    </style>"
echo "</head>"
echo "<body>"
echo "    <h1>Test Results Summary</h1>"
echo "    <div class='summary'>"
echo "        <p>Generated on: $(date)</p>"
echo "    </div>"

for report in "$REPORTS_DIR"/report_*.html; do
    if [ -f "$report" ]; then
        test_name=$(basename "$report" .html | sed 's/report_//')
        
        # Простой анализ результата (можно улучшить)
        if grep -q "assertions" "$report"; then
            status="passed"
            status_text="PASSED"
        else
            status="failed" 
            status_text="FAILED"
        fi
        
        echo "    <div class='test $status'>"
        echo "        <strong>$test_name</strong> - <span class='status'>$status_text</span>"
        echo "        <a href='$(basename "$report")' class='report-link'>View Details</a>"
        echo "    </div>"
    fi
done

echo "</body>"
echo "</html>"