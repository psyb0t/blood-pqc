#!/bin/bash
set -euo pipefail

readonly DESTINATION=/opt/blood-pqc
readonly BLOOD_VERSION=0.0.28
readonly OPENSSL_VERSION=3.5.10
readonly GITLEAKS_VERSION=8.30.1
readonly ACTIONLINT_VERSION=1.7.12
readonly OPENSSL_HASH=809c73022dfbda5dc7c6c6908cb838d59cbbace61c02f4e6b5cbf0b3c456ca03

log() {
	printf '{"time":"%s","level":"%s","file":"%s","line":%s,"func":"%s","msg":"%s"}\n' \
		"$(date -u +%FT%TZ)" "$1" "${0##*/}" "${BASH_LINENO[0]}" "${FUNCNAME[1]:-main}" "$2" >&2
}

scratch=$(mktemp -d)
trap 'rm -rf -- "$scratch"' EXIT
trap 'log ERROR "Toolchain installation failed"' ERR
exec > >(tee -a "$scratch/build.log") 2>&1

case "$(uname -m)" in
x86_64)
	blood_arch=x86_64
	scan_arch=x64
	action_arch=amd64
	blood_hash=6722f48ec0407017595c0539682077132385607710f1657e3766884a6483365b
	gitleaks_hash=551f6fc83ea457d62a0d98237cbad105af8d557003051f41f3e7ca7b3f2470eb
	actionlint_hash=8aca8db96f1b94770f1b0d72b6dddcb1ebb8123cb3712530b08cc387b349a3d8
	;;
aarch64)
	blood_arch=arm64
	scan_arch=arm64
	action_arch=arm64
	blood_hash=657610f36a2c0b04148a651f2f1308f58ef304e11f2991a4b7e0ad2207db1bce
	gitleaks_hash=e4a487ee7ccd7d3a7f7ec08657610aa3606637dab924210b3aee62570fb4b080
	actionlint_hash=325e971b6ba9bfa504672e29be93c24981eeb1c07576d730e9f7c8805afff0c6
	;;
*)
	log ERROR "Unsupported toolchain architecture"
	exit 1
	;;
esac

fetch() {
	local url=$1 digest=$2 output=$3
	curl --proto '=https' --tlsv1.2 --fail --silent --show-error --location --retry 3 "$url" -o "$output"
	printf '%s  %s\n' "$digest" "$output" | sha256sum --check
}

mkdir -p "$DESTINATION"/{bin,blood}
blood_archive="blood-$BLOOD_VERSION-linux-$blood_arch.tar.gz"
fetch "https://github.com/anomalyco/blood/releases/download/v$BLOOD_VERSION/$blood_archive" "$blood_hash" "$scratch/$blood_archive"
tar --extract --gzip --file "$scratch/$blood_archive" --directory "$DESTINATION/blood" --no-same-owner
gitleaks_archive="gitleaks_${GITLEAKS_VERSION}_linux_${scan_arch}.tar.gz"
fetch "https://github.com/gitleaks/gitleaks/releases/download/v$GITLEAKS_VERSION/$gitleaks_archive" "$gitleaks_hash" "$scratch/$gitleaks_archive"
tar --extract --gzip --file "$scratch/$gitleaks_archive" --directory "$DESTINATION/bin" --no-same-owner gitleaks
action_archive="actionlint_${ACTIONLINT_VERSION}_linux_${action_arch}.tar.gz"
fetch "https://github.com/rhysd/actionlint/releases/download/v$ACTIONLINT_VERSION/$action_archive" "$actionlint_hash" "$scratch/$action_archive"
tar --extract --gzip --file "$scratch/$action_archive" --directory "$DESTINATION/bin" --no-same-owner actionlint

openssl_archive="openssl-$OPENSSL_VERSION.tar.gz"
fetch "https://github.com/openssl/openssl/releases/download/openssl-$OPENSSL_VERSION/$openssl_archive" "$OPENSSL_HASH" "$scratch/$openssl_archive"
mkdir "$scratch/openssl"
tar --extract --gzip --file "$scratch/$openssl_archive" --directory "$scratch/openssl" --strip-components=1 --no-same-owner
cd "$scratch/openssl"
./config no-shared no-tests no-apps no-docs --prefix="$DESTINATION/openssl" --libdir=lib
make -j4 build_sw
make install_dev
