option("lmp_path")
    set_default("")
    set_showmenu(true)
    set_description("Path to lmp install prefix or xmake package output root")


target("symc")
    set_kind("$(kind)")
    set_languages("c99")
    add_includedirs(".", {public = true})
    add_headerfiles("symc.h")

    add_files("data.c", "expr/*.c")

    on_load(function (target)
        local lmp_path = get_config("lmp_path")
        if not lmp_path or lmp_path == "" then
            raise("Set --lmp_path to the lmp location")
        end
        lmp_path = path.absolute(lmp_path)

        local is_package_repo = os.isdir(path.join(lmp_path, "packages"))

        if is_package_repo then
            -- package 模式：交给 xmake 包系统自动处理
            add_repositories("lmp-local " .. lmp_path)
            add_requires("lmp")
            target:add("packages", "lmp")
        else
            -- install 模式：手动指定头文件、库目录和链接库
            target:add("rpathdirs", path.join(lmp_path, "lib"))
            target:add("includedirs", path.join(lmp_path, "include"))
            target:add("linkdirs", path.join(lmp_path, "lib"))
            target:add("links", "lmp")
            if not is_plat("windows") then
                target:add("links", "m")
            end
        end
    end)