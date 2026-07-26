#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BINARY="$SCRIPT_DIR/main"
TIPS_DIR="$SCRIPT_DIR/Docs"

# --- colors ---
RED='\033[0;31m'
GREEN='\033[0;32m'
CYAN='\033[0;36m'
BOLD='\033[1m'
RESET='\033[0m'

print_banner() {
    echo ""
    echo -e "${CYAN}  ┌──────────────────────────────────────────────────────────┐${RESET}"
    echo -e "${CYAN}  │${RESET}                  ${BOLD}${CYAN}Linux Tips - Setup${RESET}                     ${CYAN}│${RESET}"
    echo -e "${CYAN}  └──────────────────────────────────────────────────────────┘${RESET}"
    echo ""
}

check_deps() {
    echo -e "${BOLD}[1/3]${RESET} Checking dependencies..."

    if ! command -v gcc &>/dev/null; then
        echo -e "${RED}  ✗ gcc not found. Please install it:${RESET}"
        echo "    Arch:   sudo pacman -S gcc"
        echo "    Debian: sudo apt install gcc"
        echo "    Fedora: sudo dnf install gcc"
        exit 1
    fi
    echo -e "${GREEN}  ✓ gcc found${RESET}"

    if [ ! -d "$TIPS_DIR" ]; then
        echo -e "${RED}  ✗ Docs/ directory not found in $SCRIPT_DIR${RESET}"
        exit 1
    fi
    echo -e "${GREEN}  ✓ Docs/ directory found ($(ls "$TIPS_DIR"/*.txt 2>/dev/null | wc -l) tip files)${RESET}"
}

compile() {
    echo ""
    echo -e "${BOLD}[2/3]${RESET} Compiling..."

    if gcc -Wall -Wextra -O2 -flto "$SCRIPT_DIR/main.c" "$SCRIPT_DIR/display.c" -o "$BINARY" 2>&1; then
        echo -e "${GREEN}  ✓ Compiled successfully${RESET}"
    else
        echo -e "${RED}  ✗ Compilation failed${RESET}"
        exit 1
    fi
}

setup_shell_hook() {
    echo ""
    echo -e "${BOLD}[3/3]${RESET} Setting up shell hook..."

    HOOK_LINE="# --- daily linux tip ---"
    HOOK_BIN="\"$BINARY\""
    HOOK_BLOCK="$HOOK_LINE
_tip_bin=$HOOK_BIN
[ -x \"\$_tip_bin\" ] && \"\$_tip_bin\""

    SHELL_RC=""
    if [ -n "${ZSH_VERSION:-}" ] || [ "$SHELL" = "$(which zsh 2>/dev/null)" ]; then
        SHELL_RC="$HOME/.zshrc"
    elif [ -n "${BASH_VERSION:-}" ] || [ "$SHELL" = "$(which bash 2>/dev/null)" ]; then
        SHELL_RC="$HOME/.bashrc"
    fi

    if [ -z "$SHELL_RC" ]; then
        echo -e "${RED}  ✗ Could not detect shell. Add this to your shell rc manually:${RESET}"
        echo ""
        echo "    $HOOK_BLOCK"
        return
    fi

    if [ ! -f "$SHELL_RC" ]; then
        echo "" > "$SHELL_RC"
    fi

    if grep -qF "# --- daily linux tip ---" "$SHELL_RC" 2>/dev/null; then
        echo -e "${GREEN}  ✓ Shell hook already exists in $SHELL_RC${RESET}"
        sed -i "/# --- daily linux tip ---/,/\\[_tip_bin\\]/c\\# --- daily linux tip ---\n_tip_bin=$HOOK_BIN\n[ -x \"\$_tip_bin\" ] && \"\$_tip_bin\"" "$SHELL_RC"
        echo -e "${GREEN}  ✓ Updated shell hook path in $SHELL_RC${RESET}"
    else
        echo "" >> "$SHELL_RC"
        echo "$HOOK_BLOCK" >> "$SHELL_RC"
        echo -e "${GREEN}  ✓ Added shell hook to $SHELL_RC${RESET}"
    fi
}

print_banner
check_deps
compile
setup_shell_hook

echo ""
echo -e "${CYAN}  ┌──────────────────────────────────────────────────────────┐${RESET}"
echo -e "${CYAN}  │${RESET}  ${GREEN}Setup complete!${RESET} Open a new terminal to see a tip.        ${CYAN}│${RESET}"
echo -e "${CYAN}  │${RESET}  Run ${BOLD}$BINARY${RESET} anytime to see another tip.         ${CYAN}│${RESET}"
echo -e "${CYAN}  └──────────────────────────────────────────────────────────┘${RESET}"
echo ""
