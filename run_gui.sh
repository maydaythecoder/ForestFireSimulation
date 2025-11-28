#!/bin/bash
if ! command -v gnuplot >/dev/null 2>&1; then
    echo "Installing gnuplot..."
    if [[ "$OSTYPE" == "darwin"* ]]; then
        if command -v brew >/dev/null 2>&1; then
            brew install gnuplot
        else
            echo "Please install Homebrew first: /bin/bash -c \"\$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)\""
            echo "Then run: brew install gnuplot"
            exit 1
        fi
    else
        echo "Please install gnuplot: sudo apt-get install gnuplot (Ubuntu/Debian) or sudo yum install gnuplot (RHEL/CentOS)"
        exit 1
    fi
fi

if [ -z "$1" ]; then
    echo "Usage: $0 <simulation_directory>"
    echo "Example: $0 t500_L200_FF500_M4"
    echo ""
    echo "Available directories:"
    ls -d t*_L*_FF*_M* 2>/dev/null | head -5
    exit 1
fi

DIR="$1"
if [ ! -d "$DIR" ]; then
    echo "Directory $DIR not found!"
    exit 1
fi

cd "$DIR"

# Detect appropriate terminal for the OS
if [[ "$OSTYPE" == "darwin"* ]]; then
    TERM_TYPE="qt"
else
    TERM_TYPE="x11"
fi

if [ -f "density.dat" ]; then
    echo "Opening density plot..."
    gnuplot -e "set term $TERM_TYPE; plot 'density.dat' using 1:2 with lines title 'Tree Density'; pause -1" &
fi

if [ -f "clusterstat0.dat" ]; then
    echo "Opening cluster statistics..."
    gnuplot -e "set term $TERM_TYPE; set title 'Cluster Statistics'; set xlabel 'Cluster Size'; set ylabel 'Count'; plot 'clusterstat0.dat' using 1:2 with points title 'Clusters'; pause -1" &
fi

echo "GUI windows opened. Close them when done."
wait

