SRCS = main.c term.c error.c server.c xtob.c protocol.c checksum.c
OBJS = $(SRCS:.c=.o)
DEPS = $(SRCS:.c=.d)

# adjust as appropriate. 
# -O4 is clang specific; UNIX_LIKE indicates support for tty ioctls and non-POSIX termios extensions.

CFLAGS = -g -Wall -DUNIX_LIKE
#CFLAGS = -O4 -Wall -DUNIX_LIKE

%.d: %.c
	$(CC) $(CPPFLAGS) -MM -MP -MT '$(@:.d=.o) $@' -MF $@ $<

.PHONY: all
all: hostcm

.PHONY: clean
clean:
	rm -f $(OBJS) hostcm

hostcm: $(OBJS)
	$(CC) $(CFLAGS) -o hostcm $(OBJS)

-include $(DEPS)
