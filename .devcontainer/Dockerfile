FROM debian:bookworm-slim

ENV DEBIAN_FRONTEND=noninteractive

# install env tools
RUN apt update && \
	apt install -y \
	git \
	curl \
	bat \
	vim \
	btop
# C tools
RUN apt install -y \
	build-essential \
	clang \
	gdb \
	valgrind

WORKDIR /workspace/pipex