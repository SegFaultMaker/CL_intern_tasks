mkdir -p logs
find . -type f -name "*.log" -not -path "./logs/*" -exec mv {} logs/ \;
