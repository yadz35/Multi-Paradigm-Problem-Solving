let mean xs =
  List.fold_left (fun s x -> s +. float_of_int x) 0. xs
  /. float_of_int (List.length xs)

let median xs =
  let sorted = List.sort compare xs in
  let n = List.length sorted in
  let middle = float_of_int (List.nth sorted (n / 2)) in
  if n mod 2 = 1 then middle
  else (middle +. float_of_int (List.nth sorted (n / 2 - 1))) /. 2.

let mode xs =
  let counts = List.map (fun x ->
    (x, List.fold_left (fun n y -> if x = y then n+1 else n) 0 xs))
    (List.sort_uniq compare xs) in
  let best = List.fold_left (fun n (_, c) -> max n c) 0 counts in
  if best <= 1 then [] else
    List.map fst (List.filter (fun (_, c) -> c = best) counts)

let () =
  try
    print_string "Enter count: "; flush stdout;
    let n = read_int () in
    print_string "Enter integers: "; flush stdout;
    let xs = read_line () |> String.split_on_char ' '
      |> List.filter (fun s -> s <> "") |> List.map int_of_string in
    if n <= 0 || List.length xs <> n then failwith "Invalid count";
    let modes = mode xs in
    Printf.printf "Mean: %.2f\nMedian: %.2f\nMode: %s\n"
      (mean xs) (median xs)
      (if modes = [] then "none" else
        String.concat " " (List.map string_of_int modes))
  with _ -> prerr_endline "Invalid input"; exit 1
