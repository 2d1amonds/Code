with Ada.Text_IO;       use Ada.Text_IO;
with Ada.Command_Line;  use Ada.Command_Line;
with Ada.Strings;       use Ada.Strings;
with Ada.Strings.Fixed; use Ada.Strings.Fixed;
with Wprimes;

procedure Wprogram is

   function Text (x : Natural) return String is
   begin
      return Trim (Natural'Image (x), Left);
   end Text;

begin
   if Argument_Count < 1 then
      Put_Line ("uzycie: ./wprogram liczba ... liczba");
      return;
   end if;

   declare
      Liczby : array (1 .. Argument_Count) of Positive;
   begin
      for I in Liczby'Range loop
         begin
            Liczby (I) := Positive'Value (Argument (I));
         exception
            when Constraint_Error =>
               Put_Line ("argument " & Text (I) &
                         " musi byc liczba calkowita z zakresu 1 .." &
                         Positive'Image (Positive'Last));
               return;
         end;
      end loop;

      for I in Liczby'Range loop
         Put_Line ("totient(" & Text (Liczby (I)) & ") = " &
                   Text (Wprimes.Totient (Liczby (I))));
      end loop;
   end;
end Wprogram;

-- gnatmake wprogram.adb
-- ./wprogram liczba ... liczba