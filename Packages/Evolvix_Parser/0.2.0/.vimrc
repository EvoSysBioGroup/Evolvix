set nocompatible              " be iMproved, required
filetype off                  " required

" set the runtime path to include Vundle and initialize
set rtp+=~/.vim/bundle/Vundle.vim
call vundle#begin()
" alternatively, pass a path where Vundle should install plugins
"call vundle#begin('~/some/path/here')
"
" let Vundle manage Vundle, required
Plugin 'gmarik/Vundle.vim'

" The following are examples of different formats supported.
" Keep Plugin commands between vundle#begin/end.
" plugin on GitHub repo
Plugin 'Valloric/YouCompleteMe'
Plugin 'scrooloose/syntastic'

" All of your Plugins must be added before the following line
call vundle#end()            " required
"filetype plugin indent on    " required
" To ignore plugin indent changes, instead use:
filetype plugin on
"
" Brief help
" :PluginList       - lists configured plugins
" :PluginInstall    - installs plugins; append `!` to update or just :PluginUpdate
" :PluginSearch foo - searches for foo; append `!` to refresh local cache
" :PluginClean      - confirms removal of unused plugins; append `!` to auto-approve removal
"
" see :h vundle for more details or wiki for FAQ
" Put your non-Plugin stuff after this line

set expandtab
set shiftwidth=4
set tabstop=4
syntax on
set nu
set autoindent
set smartindent

let g:ycm_collect_identifiers_from_tags_files = 1
let g:ycm_confirm_extra_conf = 0

function! ToggleLocList()
    let old_win = winnr('$')
    lclose
    if old_win == winnr('$')
        lopen
    endif
endfunction

nmap <leader>l :call ToggleLocList()<CR>

set statusline+=%#warningmsg#
set statusline+=%*
let g:syntastic_always_populate_loc_list = 1
let g:syntastic_auto_loc_list = 1
let g:syntastic_check_on_wq = 0

highlight SyntasticError ctermbg=none
highlight SyntasticError ctermfg=none

highlight trailing_whitespace ctermbg=Magenta
set hls
match trailing_whitespace /\s\+$\|\n\+\%$/
autocmd BufWrite * %s/\s\+$\|\n\+\%$//ge

highlight ColorColumn ctermbg=darkgrey
set colorcolumn=80

autocmd Filetype c,cpp inoremap <buffer> { {<CR>}<Esc>ko
autocmd Filetype c,cpp inoremap <buffer> ( ()<Left>

function! CollapseLicense()
    let line = getline(4)
    let license_match = matchstr(line, 'Evolvix Contributors License Agreement')
    if !empty(license_match)
        let folded = foldclosed(1)
        "less than 1 if already folded
        if folded < 1
            1
            normal! zf40j
        endif
    endif
endfunction
autocmd BufReadPost * call CollapseLicense()
