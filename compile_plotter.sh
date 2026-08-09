# We'll be compiling the shared object libgnuplot_piper.so from the source gnu_wrapper.o and the header files as well
#

# Compiling code
gcc -c -fPIC -Wall -Wextra -std=c11 gnu_wrapper.c -o gnu_wrapper.o 
# -c flag is compile-only (so it doesn't become an executable)
# Compiled to shared object
gcc -shared gnu_wrapper.o -o libgnuplot_piper.so

# making it user-available
mkdir -p $HOME/.local/include $HOME/.local/lib
cp gnuplot_piper.h $HOME/.local/include/
cp libgnuplot_piper.so $HOME/.local/lib/

echo "Plot wrapper library successfuly installed. Run again for updates"

# Note: this assumes gcc is already installed and available via cli. We're also assuming that gnuplot is available, else install (for linux) using install_gnuplot.sh
